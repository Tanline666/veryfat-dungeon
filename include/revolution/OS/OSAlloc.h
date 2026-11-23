#ifndef RVL_SDK_OS_ALLOC_H
#define RVL_SDK_OS_ALLOC_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

extern volatile s32 __OSCurrHeap;

void* OSAllocFromHeap(s32 handle, s32 size);
void OSFreeToHeap(s32 handle, void* p);
s32 OSSetCurrentHeap(s32 handle);
/**
 * @~english @brief Initializes memory allocation processing and the arena for
 * heaps.
 * @~japanese @brief メモリ割り当て処理とヒープのアリーナを初期化する。
 *
 * @~english @param start Start address of arena
 * @~japanese @param start アリーナの先頭アドレス
 * @~english @param end End address of arena
 * @~japanese @param end アリーナの末尾アドレス
 * @~english @param numHeaps Max number of active heaps
 * @~japanese @param numHeaps アクティブなヒープの最大数
 * @~english @return Arena start address
 * @~japanese @return アリーナの先頭アドレス
 */
void* OSInitAlloc(void* start, void* end, s32 numHeaps);
s32 OSCreateHeap(void* start, void* end);

#ifdef __cplusplus
}
#endif
#endif
