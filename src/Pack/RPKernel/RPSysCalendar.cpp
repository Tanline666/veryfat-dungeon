#include <Pack/RPKernel.h>

RP_SINGLETON_IMPL(RPSysCalendar);

RPSysCalendar::RPSysCalendar() {}

RPTime32 RPSysCalendar::getCalendarTime32() {
    OSCalendarTime calTime;

    s64 time = OSGetTime();
    OSTicksToCalendarTime(time, &calTime);
    return calTime.min | (calTime.hour << 6) | (calTime.mday << 11) |
           (calTime.year << 20) | (calTime.month << 16);
}

RPTime16 RPSysCalendar::getCalendarTime16() {
    OSCalendarTime calTime;

    s64 time = OSGetTime();
    OSTicksToCalendarTime(time, &calTime);
    return calTime.mday | (calTime.year - 2000) << 9 | calTime.month * 32;
}

void RPSysCalendar::STUB() {}

RPSysCalendar::~RPSysCalendar() {}
