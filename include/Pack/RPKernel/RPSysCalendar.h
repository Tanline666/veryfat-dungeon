#ifndef RP_KERNEL_CALENDAR_H
#define RP_KERNEL_CALENDAR_H

#include <Pack/RPSingleton.h>

class RPSysCalendar {
    RP_SINGLETON_DECL(RPSysCalendar);

public:
    RPTime32 getCalendarTime32();
    /**
     * @~english @brief Gets the current clock time represented as a 16-bit
     * calendar time
     */
    RPTime16 getCalendarTime16();

    void STUB();
};

#endif
