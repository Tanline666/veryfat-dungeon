#include <revolution/OS.h>

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif
DECL_WEAK void OSReport(const char* msg, ...) {
#if defined(PRODUCT) || defined(RELEASE)
#pragma unused(msg)
#else
    va_list vlist;
    va_start(vlist, msg);
    vprintf(msg, vlist);
    va_end(vlist);
#endif
}

#ifdef __cplusplus
}
#endif
