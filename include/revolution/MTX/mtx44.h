#ifndef RVL_SDK_MTX_MTX44_H
#define RVL_SDK_MTX_MTX44_H
#include <types.h>

#include <revolution/MTX/mtxtypes.h>
#ifdef __cplusplus
extern "C" {
#endif

void C_MTXFrustum(Mtx44 mtx, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXPerspective(Mtx44 mtx, f32 fovy, f32 aspect, f32 n, f32 f);
/**
 * @~english @brief Creates a 4x4 matrix for orthographic projection.
 * @~japanese @brief 正射影のための4x4行列を作成する。
 *
 * @~english @param[out] m Buffer storing 4x4 matrix
 * @~japanese @param[out] m 4x4行列を格納するバッファ
 * @~english @param[in] t Top edge of viewing volume
 * @~japanese @param[in] t ビューイング体積の上辺
 * @~english @param[in] b Bottom edge of viewing volume
 * @~japanese @param[in] b ビューイング体積の下辺
 * @~english @param[in] l Left edge of viewing volume
 * @~japanese @param[in] l ビューイング体積の左辺
 * @~english @param[in] r Right edge of viewing volume
 * @~japanese @param[in] r ビューイング体積の右辺
 * @~english @param[in] n Positive distance to near clipping plane
 * @~japanese @param[in] n ニアクリッピング面への正の距離
 * @~english @param f Positive distance to far clipping plane
 * @~japanese @param[in] f ファークリッピング面への正の距離
 */
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);

#ifdef __cplusplus
}
#endif
#endif
