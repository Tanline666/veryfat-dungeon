#ifndef MSL_PRINTF_H
#define MSL_PRINTF_H
#include <MSL/stdarg.h>
#include <MSL/stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

int vprintf(const char* format, va_list arg);
int sprintf(char* s, const char* format, ...);
int snprintf(char* s, size_t n, const char* format, ...);
int vsprintf(char* s, const char* format, va_list arg);
/**
 * @~english @brief Outputs formatted strings to a character buffer.
 * @~japanese @brief フォーマット文字列を文字バッファに出力する。
 *
 * @~english @param s Pointer to character buffer
 * @~japanese @param s 文字バッファへのポインタ
 * @~english @param n Buffer size
 * @~japanese @param n バッファのサイズ
 * @~english @param format Pointer to formatted string
 * @~japanese @param format フォーマット文字列へのポインタ
 * @~english @param arg Variable argument list
 * @~japanese @param arg 可変引数リスト
 * @return int
 */
int vsnprintf(char* s, size_t n, const char* format, va_list arg);

#ifdef __cplusplus
}
#endif
#endif
