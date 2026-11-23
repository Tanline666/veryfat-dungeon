#ifndef RVL_SDK_OS_FATAL_H
#define RVL_SDK_OS_FATAL_H
#include <types.h>

#include <revolution/GX/GXTypes.h>
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @~english @brief Displays a message on the TV screen and halts the program.
 * @~japanese @brief テレビ画面にメッセージを表示し、プログラムを止まる。
 *
 * @param textColor
 * @param bgColor
 * @param msg
 */
void OSFatal(GXColor textColor, GXColor bgColor, const char* msg);

#ifdef __cplusplus
}
#endif
#endif
