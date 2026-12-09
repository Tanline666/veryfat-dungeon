#ifndef RP_ASSERT_H
#define RP_ASSERT_H
#include <Pack/types_pack.h>

#include <egg/prim.h>

/**
 * @~english @brief Logs a formatted message to the console
 */
#define RP_PRINT(...) EGG_PRINT(__VA_ARGS__)

/**
 * @~english @brief Asserts that a condition holds true
 * @details If the assertion fails, program execution is halted and the
 * expression is displayed.
 */
#define RP_ASSERT(EXP) EGG_ASSERT(EXP)

/**
 * @~english @brief Asserts that a condition holds true
 * @details If the assertion fails, program execution is halted and the provided
 * message is displayed.
 */
#define RP_ASSERT_MSG(EXP, ...) EGG_ASSERT_MSG(EXP, __VA_ARGS__)

#define RP_ASSERT_LINE EGG_ASSERT_LINE

#define RP_ASSERT_LINE_MSG(EXP, LINE, ...)                                     \
    EGG_ASSERT_LINE_MSG(EXP, LINE, __VA_ARGS__)

#endif
