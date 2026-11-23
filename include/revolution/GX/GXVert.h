#ifndef RVL_SDK_GX_VERT_H
#define RVL_SDK_GX_VERT_H
#include <types.h>

#include <revolution/GX/GXHardware.h>
#ifdef __cplusplus
extern "C" {
#endif

static inline void GXCmd1u8(u8 uc) {
    WGPIPE.uc = uc;
}

static inline void GXCmd1u16(u16 us) {
    WGPIPE.us = us;
}

static inline void GXCmd1u32(u32 ul) {
    WGPIPE.ui = ul;
}

/**
 * @~english @brief Sets a vertex's position attribute.
 * @~japanese @brief 頂点の位置属性を設定する。
 *
 * @~english @param x Floating point x-axis
 * @~japanese @param x 浮動小数点のX座軸
 * @~english @param y Floating point y-axis
 * @~japanese @param y 浮動小数点のY座軸
 * @~english @param z Floating point z-axis
 * @~japanese @param z 浮動小数点のz座軸
 */
static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GX_WRITE_F32(x);
    GX_WRITE_F32(y);
    GX_WRITE_F32(z);
}

/**
 * @~english @brief Sets a vertex's position attribute.
 * @~japanese @brief 頂点の位置属性を設定する。
 *
 * @~english @param x Unsigned 8-bit integer x-axis
 * @~japanese @param x 8ビット符号なし整数のX座軸
 * @~english @param y Unsigned 8-bit integer y-axis
 * @~japanese @param y 8ビット符号なし整数のY座軸
 * @~english @param z Unsigned 8-bit integer z-axis
 * @~japanese @param z 8ビット符号なし整数のZ座軸
 */
static inline void GXPosition3u8(u8 x, u8 y, u8 z) {
    GX_WRITE_U8(x);
    GX_WRITE_U8(y);
    GX_WRITE_U8(z);
}

/**
 * @~english @brief Sets a vertex's position attribute.
 * @~japanese @brief 頂点の位置属性を設定する。
 *
 * @~english @param x Signed 8-bit integer x-axis
 * @~japanese @param x 8ビット符号付き整数のX座軸
 * @~english @param y Signed 8-bit integer y-axis
 * @~japanese @param y 8ビット符号付き整数のY座軸
 * @~english @param z Signed 8-bit integer z-axis
 * @~japanese @param z 8ビット符号付き整数のZ座軸
 */
static inline void GXPosition3s8(s8 x, s8 y, s8 z) {
    GX_WRITE_S8(x);
    GX_WRITE_S8(y);
    GX_WRITE_S8(z);
}

static inline void GXPosition3u16(u16 x, u16 y, u16 z) {
    GX_WRITE_U16(x);
    GX_WRITE_U16(y);
    GX_WRITE_U16(z);
}

static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    WGPIPE.s = x;
    WGPIPE.s = y;
    WGPIPE.s = z;
}

/**
 * @~english @brief Sets a vertex's position attribute.
 * @~japanese @brief 頂点の位置属性を設定する。
 *
 * @~english @param x Floating point x-axis
 * @~japanese @param x 浮動小数点のX座軸
 * @~english @param y Floating point y-axis
 * @~japanese @param y 浮動小数点のY座軸
 */
static inline void GXPosition2f32(f32 x, f32 y) {
    GX_WRITE_F32(x);
    GX_WRITE_F32(y);
}

static inline void GXPosition2u8(u8 x, u8 y) {
    GX_WRITE_U8(x);
    GX_WRITE_U8(y);
}

static inline void GXPosition2s8(s8 x, s8 y) {
    GX_WRITE_S8(x);
    GX_WRITE_S8(y);
}

static inline void GXPosition2u16(u16 x, u16 y) {
    GX_WRITE_U16(x);
    GX_WRITE_U16(y);
}

static inline void GXPosition2s16(s16 x, s16 y) {
    WGPIPE.s = x;
    WGPIPE.s = y;
}

static inline void GXPosition1x16(u16 us) {
    GX_WRITE_U16(us);
}

static inline void GXPosition1x8(u8 uc) {
    GX_WRITE_U8(uc);
}

static inline void GXNormal3f32(f32 x, f32 y, f32 z) {
    GX_WRITE_F32(x);
    GX_WRITE_F32(y);
    GX_WRITE_F32(z);
}

static inline void GXNormal3u16(s16 x, s16 y, s16 z) {
    GX_WRITE_U16(x);
    GX_WRITE_U16(y);
    GX_WRITE_U16(z);
}

static inline void GXNormal3s16(s16 x, s16 y, s16 z) {
    WGPIPE.s = x;
    WGPIPE.s = y;
    WGPIPE.s = z;
}

static inline void GXNormal3u8(u8 x, u8 y, u8 z) {
    GX_WRITE_U8(x);
    GX_WRITE_U8(y);
    GX_WRITE_U8(z);
}

static inline void GXNormal3s8(s8 x, s8 y, s8 z) {
    GX_WRITE_S8(x);
    GX_WRITE_S8(y);
    GX_WRITE_S8(z);
}

static inline void GXNormal1x16(u16 us) {
    WGPIPE.us = us;
}

static inline void GXNormal1x8(u8 uc) {
    WGPIPE.uc = uc;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    WGPIPE.uc = r;
    WGPIPE.uc = g;
    WGPIPE.uc = b;
    WGPIPE.uc = a;
}

static inline void GXColor1u32(u32 color) {
    WGPIPE.ui = color;
}

static inline void GXColor3u8(u8 r, u8 g, u8 b) {
    WGPIPE.uc = r;
    WGPIPE.uc = g;
    WGPIPE.uc = b;
}

static inline void GXColor1u16(u16 us) {
    WGPIPE.us = us;
}

static inline void GXColor1x16(u16 us) {
    WGPIPE.us = us;
}

static inline void GXColor1x8(u8 uc) {
    WGPIPE.uc = uc;
}

static inline void GXTexCoord2f32(f32 x, f32 y) {
    WGPIPE.f = x;
    WGPIPE.f = y;
}

static inline void GXTexCoord2s16(s16 x, s16 y) {
    WGPIPE.s = x;
    WGPIPE.s = y;
}

static inline void GXTexCoord2u16(u16 x, u16 y) {
    WGPIPE.us = x;
    WGPIPE.us = y;
}

static inline void GXTexCoord2s8(s8 x, s8 y) {
    WGPIPE.c = x;
    WGPIPE.c = y;
}

static inline void GXTexCoord2u8(u8 x, u8 y) {
    WGPIPE.uc = x;
    WGPIPE.uc = y;
}

static inline void GXTexCoord1f32(f32 f) {
    WGPIPE.f = f;
}

static inline void GXTexCoord1s16(s16 s) {
    WGPIPE.s = s;
}

static inline void GXTexCoord1u16(u16 us) {
    WGPIPE.us = us;
}

static inline void GXTexCoord1s8(s8 c) {
    WGPIPE.c = c;
}

static inline void GXTexCoord1u8(u8 uc) {
    WGPIPE.uc = uc;
}

static inline void GXTexCoord1x16(u16 us) {
    WGPIPE.us = us;
}

static inline void GXTexCoord1x8(u8 uc) {
    WGPIPE.uc = uc;
}

#ifdef __cplusplus
}
#endif
#endif
