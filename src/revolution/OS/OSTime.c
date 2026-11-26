#include <MSL/limits.h>

#include <revolution/OS.h>

#define USEC_MAX 1000
#define MSEC_MAX 1000
#define MONTH_MAX 12
#define WEEK_DAY_MAX 7
#define YEAR_DAY_MAX 365

#define SECS_IN_MIN 60
#define SECS_IN_HOUR (SECS_IN_MIN * 60)
#define SECS_IN_DAY (SECS_IN_HOUR * 24)
#define SECS_IN_YEAR (SECS_IN_DAY * 365)

#define BIAS 0xB2575

// End of each month in standard year
static s32 YearDays[MONTH_MAX] = {0,   31,  59,  90,  120, 151,
                                  181, 212, 243, 273, 304, 334};
// End of each month in leap year
static s32 LeapYearDays[MONTH_MAX] = {0,   31,  60,  91,  121, 152,
                                      182, 213, 244, 274, 305, 335};

asm s64 OSGetTime(void) {
    // clang-format off
    nofralloc

    mftbu r3
    mftb r4

    // Check for possible carry from TBL to TBU
    mftbu r5
    cmpw r3, r5
    bne OSGetTime

    blr
    // clang-format on
}

asm u32 OSGetTick(void){
    // clang-format off
    nofralloc

    mftb r3
    blr
    // clang-format on
}

s64 __OSGetSystemTime(void) {
    BOOL enabled = OSDisableInterrupts();
    s64 time = OSGetTime() + OS_SYSTEM_TIME;
    OSRestoreInterrupts(enabled);
    return time;
}

s64 __OSTimeToSystemTime(s64 time) {
    BOOL enabled = OSDisableInterrupts();
    s64 sysTime = OS_SYSTEM_TIME + time;
    OSRestoreInterrupts(enabled);
    return sysTime;
}

static BOOL IsLeapYear(s32 year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static s32 GetYearDays(s32 year, s32 mon) {
    return (IsLeapYear(year) ? LeapYearDays : YearDays)[mon];
}

static s32 GetLeapDays(s32 year) {
    OS_DEFAULT_ASSERT(0 <= year, 292);

    if (year < 1) {
        return 0;
    }
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

static void GetDates(s32 days, OSCalendarTime* cal) {
    s32 year;
    s32 totalDays;
    s32* p_days;
    s32 month;

    OS_DEFAULT_ASSERT(0 <= days, 317);

    cal->wday = (days + 6) % WEEK_DAY_MAX;

    // WTF??
    for (year = days / YEAR_DAY_MAX;
         days < (totalDays = year * YEAR_DAY_MAX + GetLeapDays(year)); year--) {
        ;
    }
    days -= totalDays;
    cal->year = year;
    cal->yday = days;

    p_days = IsLeapYear(year) ? LeapYearDays : YearDays;
    for (month = MONTH_MAX; days < p_days[--month];) {
        ;
    }
    cal->month = month;
    cal->mday = days - p_days[month] + 1;
}

void OSTicksToCalendarTime(s64 ticks, OSCalendarTime* td) {
    s32 days, secs;
    s64 d;

    d = ticks % OSSecondsToTicks(1);
    if (d < 0) {
        d += OSSecondsToTicks(1);
        OS_DEFAULT_ASSERT(0 <= d, 362);
    }

    td->usec = OS_TICKS_TO_USEC(d) % USEC_MAX;
    td->msec = OS_TICKS_TO_MSEC(d) % MSEC_MAX;
    OS_DEFAULT_ASSERT(0 <= td->usec, 366);
    OS_DEFAULT_ASSERT(0 <= td->msec, 367);
    ticks -= d;
    OS_DEFAULT_ASSERT(ticks % OSSecondsToTicks(1) == 0, 370);

    OS_DEFAULT_ASSERT(0 <= OSTicksToSeconds(ticks) / 86400 + BIAS &&
                          OSTicksToSeconds(ticks) / 86400 + BIAS <= INT_MAX,
                      374);
    days = (OS_TICKS_TO_SEC(ticks) / SECS_IN_DAY) + BIAS;
    secs = OS_TICKS_TO_SEC(ticks) % SECS_IN_DAY;
    if (secs < 0) {
        days -= 1;
        secs += SECS_IN_DAY;
        OS_DEFAULT_ASSERT(0 <= secs, 381);
    }

    GetDates(days, td);
    td->hour = secs / 60 / 60;
    td->min = secs / 60 % 60;
    td->sec = secs % 60;
}

s64 OSCalendarTimeToTicks(const OSCalendarTime* td) {
    s64 seconds;
    s32 month;
    s32 ov_mon;
    s32 year;

    ov_mon = td->month / MONTH_MAX;
    month = td->month - (ov_mon * MONTH_MAX);

    if (month < 0) {
        month += MONTH_MAX;
        ov_mon--;
    }

    // clang-format off
    OS_DEFAULT_ASSERT((ov_mon <= 0 && 0 <= td->year + ov_mon) || (0 < ov_mon && td->year <= INT_MAX - ov_mon), 418);
    // clang-format on

    year = td->year + ov_mon;

    // clang-format off
    seconds = (s64)SECS_IN_YEAR * year +
              (s64)SECS_IN_DAY * (td->mday + GetLeapDays(year) + GetYearDays(year, month) - 1) +
              (s64)SECS_IN_HOUR * td->hour +
              (s64)SECS_IN_MIN * td->min +
              td->sec -
              (s64)0xEB1E1BF80ULL;
    // clang-format on

    return OSSecondsToTicks(seconds) + OS_MSEC_TO_TICKS((s64)td->msec) +
           OS_USEC_TO_TICKS((s64)td->usec);
}
