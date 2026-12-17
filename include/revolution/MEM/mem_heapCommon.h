#ifndef RVL_SDK_MEM_HEAP_COMMON_H
#define RVL_SDK_MEM_HEAP_COMMON_H
#include <types.h>

#include <MSL/string.h>

#include <revolution/MEM/mem_list.h>
#include <revolution/OS.h>

#ifdef __cplusplus
extern "C" {
#endif

//! From AxfxImpl::Alloc assertion
#define MEM_HEAP_INVALID_HANDLE NULL

typedef enum {
    MEM_HEAP_OPT_CLEAR_ALLOC = (1 << 0),
    MEM_HEAP_OPT_DEBUG_FILL = (1 << 1),
    MEM_HEAP_OPT_CAN_LOCK = (1 << 2)
} MEMHeapOpt;

/**
 * @~english @brief Common heap handle header.
 * @~japanese @brief 共通のヒープハンドルヘッダ。
 */
typedef struct MEMiHeapHead {
    u32 magic;     // at 0x0
    MEMLink link;  // at 0x4
    MEMList list;  // at 0xC
    u8* start;     // at 0x18
    u8* end;       // at 0x1C
    OSMutex mutex; // at 0x20

    union {
        u32 attribute;
        struct {
            u32 attribute_0_24 : 24;
            u32 opt : 8;
        };
    }; // at 0x38
} MEMiHeapHead;

void MEMiInitHeapHead(MEMiHeapHead* heap, u32 magic, void* start, void* end,
                      u16 opt);
void MEMiFinalizeHeap(MEMiHeapHead* heap);
/**
 * @~english @brief Finds the heap containing the specified memory block.
 * @~japanese @brief 指定したメモリブロックを含有するヒープを検索する。
 *
 * @~english @param memBlock Memory block to search for
 * @~japanese @param memBlock 検索対象のメモリブロック
 * @~english @return If block is found in a heap, pointer to heap handle
 * (otherwise NULL)
 * @~japanese @return
 * ブロックがヒープに見つかれば、そのヒープのハンドルへのポインタ（さもなければNULL）
 */
MEMiHeapHead* MEMFindContainHeap(const void* memBlock);

static uintptr_t GetUIntPtr(const void* p) {
    return (uintptr_t)p;
}

static int ComparePtr(const void* p0, const void* p1) {
    return (const u8*)p0 - (const u8*)p1;
}

static void* AddU32ToPtr(const void* p, u32 ofs) {
    return (void*)(GetUIntPtr(p) + ofs);
}

static void* SubU32ToPtr(const void* p, u32 ofs) {
    return (void*)(GetUIntPtr(p) - ofs);
}

static const void* AddU32ToCPtr(const void* p, u32 ofs) {
    return (const void*)(GetUIntPtr(p) + ofs);
}

static const void* SubU32ToCPtr(const void* p, u32 ofs) {
    return (const void*)(GetUIntPtr(p) - ofs);
}

static s32 GetOffsetFromPtr(const void* start, const void* end) {
    return GetUIntPtr(end) - GetUIntPtr(start);
}

static u16 GetOptForHeap(const MEMiHeapHead* heap) {
    return heap->opt;
}

static void SetOptForHeap(MEMiHeapHead* heap, u16 opt) {
    heap->opt = (u8)opt;
}

static void LockHeap(MEMiHeapHead* heap) {
    if (GetOptForHeap(heap) & MEM_HEAP_OPT_CAN_LOCK) {
        OSLockMutex(&heap->mutex);
    }
}

static void UnlockHeap(MEMiHeapHead* heap) {
    if (GetOptForHeap(heap) & MEM_HEAP_OPT_CAN_LOCK) {
        OSUnlockMutex(&heap->mutex);
    }
}

static void FillAllocMemory(MEMiHeapHead* heap, void* memBlock, u32 size) {
    if (GetOptForHeap(heap) & MEM_HEAP_OPT_CLEAR_ALLOC) {
        memset(memBlock, 0, size);
    }
}

static s32 MEMGetHeapTotalSize(const MEMiHeapHead* heap) {
    return GetOffsetFromPtr(heap, heap->end);
}

static void* MEMGetHeapStartAddress(MEMiHeapHead* heap) {
    return (void*)heap;
}

static void* MEMGetHeapEndAddress(const MEMiHeapHead* heap) {
    return heap->end;
}

#ifdef __cplusplus
}
#endif
#endif
