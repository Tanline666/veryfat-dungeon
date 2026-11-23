#ifndef RVL_SDK_MTX_TYPES_H
#define RVL_SDK_MTX_TYPES_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

#if defined(DEBUG)
#define MTX_ASSERT OS_ASSERT
#else
#define MTX_ASSERT(exp, ...) ((void)0)
#endif

typedef f32 Mtx[3][4];
//! Inferred from Pane::LoadMtx() in TFP2 DWARF
typedef f32 (*MtxPtr)[4];
typedef f32 Mtx44[4][4];

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef struct Vec2 {
    f32 x, y;
} Vec2;

typedef struct Quaternion {
    f32 x, y, z, w;
} Quaternion;

#ifdef __cplusplus
}
#endif
#endif
