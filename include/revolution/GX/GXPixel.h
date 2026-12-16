#ifndef RVL_SDK_GX_PIXEL_H
#define RVL_SDK_GX_PIXEL_H
#include <types.h>

#include <revolution/GX/GXTypes.h>
#include <revolution/MTX.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _GXFogAdjTable {
    u16 r[10]; // at 0x0
} GXFogAdjTable;

#define GX_FOG_ADJ_TABLE_SZ 10

/**
 * @~english @brief Enables fog and sets fog parameters.
 * @~japanese @brief フォグを使用可能にし、フォグパラメータを設定する。
 *
 * @~english @param type Fog function
 * @~japanese @param type フォグ関数
 * @~english @param startz Minimum Z coordinate where fog function is active
 * @~japanese @param startz フォグ関数がアクティブである最小Z座軸
 * @~english @param endz Maximum Z coordinate where fog function is active
 * @~japanese @param endz フォグ関数がアクティブである最大Z座軸
 * @~english @param nearz Near plane
 * @~japanese @param nearz ニア面
 * @~english @param farz Far plane
 * @~japanese @param farz ファー面
 * @~english @param color Fog colour in RGB format (alpha is not read)
 * @~japanese @param color
 * RGBフォーマットでのフォグカラー（アルファ値は読めない）
 */
void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz,
              GXColor color);
void GXInitFogAdjTable(GXFogAdjTable* table, u16 width, const Mtx44 proj);
void GXSetFogRangeAdj(GXBool enable, u16 center, const GXFogAdjTable* table);
void GXSetBlendMode(GXBlendMode mode, GXBlendFactor src, GXBlendFactor dst,
                    GXLogicOp op);
void GXSetColorUpdate(GXBool enable);
void GXSetAlphaUpdate(GXBool enable);
/**
 * @~english @brief Sets the embedded frame buffer's Z buffer compare mode.
 * @~japanese @brief 混載フレームバッファのZバッファ比較モードを設定する。
 *
 * @~english @param compare_enable Whether to compare Z values
 * @~japanese @param compare_enable Z値を比較するかどうか
 * @~english @param func Z value comparison function
 * @~japanese @param func Z値の比較関数
 * @~english @param update_enable Whether to update the Z value after the
 * comparison operation
 * @~japanese @param update_enable 比較演算後にZ値を更新するかどうか
 */
void GXSetZMode(GXBool compare_enable, GXCompare func, GXBool update_enable);
void GXSetZCompLoc(GXBool beforeTex);
void GXSetPixelFmt(GXPixelFmt pixelFmt, GXZFmt16 zFmt);
void GXSetDither(GXBool enable);
void GXSetDstAlpha(GXBool enable, u8 alpha);
void GXSetFieldMask(GXBool enableEven, GXBool enableOdd);
void GXSetFieldMode(GXBool texLOD, GXBool adjustAR);

#ifdef __cplusplus
}
#endif
#endif
