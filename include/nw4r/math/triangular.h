#ifndef NW4R_MATH_TRIANGULAR_H
#define NW4R_MATH_TRIANGULAR_H
#include <nw4r/types_nw4r.h>

#include <nw4r/math/arithmetic.h>
#include <nw4r/math/constant.h>

/******************************************************************************
 *
 * Macros to convert between units
 *
 ******************************************************************************/
// [0, 65535] -> [0.0, 256.0f]
#define NW4R_MATH_IDX_TO_FIDX(x) ((x) * (1.0f / 256.0f))

// Convert degrees <-> lookup-table index
#define NW4R_MATH_DEG_TO_FIDX(x) ((x) * (256.0f / 360.0f))
#define NW4R_MATH_FIDX_TO_DEG(x) ((x) * (360.0f / 256.0f))

// Convert radians <-> lookup-table index
#define NW4R_MATH_RAD_TO_FIDX(x) ((x) * (128.0f / NW4R_MATH_PI))
#define NW4R_MATH_FIDX_TO_RAD(x) ((x) * (NW4R_MATH_PI / 128.0f))

// Convert degrees <-> radians
#define NW4R_MATH_DEG_TO_RAD(x) ((x) * (NW4R_MATH_PI / 180.0f))
#define NW4R_MATH_RAD_TO_DEG(x) ((x) * (180.0f / NW4R_MATH_PI))

namespace nw4r {
namespace math {

namespace detail {

struct SinCosSample {
    f32 sin_val;   // at 0x0
    f32 cos_val;   // at 0x4
    f32 sin_delta; // at 0x8
    f32 cos_delta; // at 0xC
};

extern const SinCosSample gSinCosTbl[257];
} // namespace detail

/******************************************************************************
 *
 * Sin functions
 *
 ******************************************************************************/
f32 SinFIdx(f32 fidx);

inline f32 SinIdx(u16 idx) {
    return SinFIdx(NW4R_MATH_IDX_TO_FIDX(U16ToF32(idx)));
}
inline f32 SinDeg(f32 deg) {
    return SinFIdx(NW4R_MATH_DEG_TO_FIDX(deg));
}
inline f32 SinRad(f32 rad) {
    return SinFIdx(NW4R_MATH_RAD_TO_FIDX(rad));
}

/**
 * @~english @brief Finds the cosine of a given value by table lookup.
 * @~japanese @brief 指定した値の余弦をテーブル引きで求める。
 *
 * @~english @param fidx An angle in units of 1/256th of a circle
 * @~japanese @param fidx 1円周を256とする角度
 * @~english @return Approximate value of the cosine of fidx
 * @~japanese @return fidxに対する余弦の近似値
 */
f32 CosFIdx(f32 fidx);

inline f32 CosDeg(f32 deg) {
    return CosFIdx(NW4R_MATH_DEG_TO_FIDX(deg));
}
inline f32 CosRad(f32 rad) {
    return CosFIdx(NW4R_MATH_RAD_TO_FIDX(rad));
}

/******************************************************************************
 *
 * Tangent functions
 *
 ******************************************************************************/
inline f32 TanFIdx(f32 fidx) {
    return std::tanf(NW4R_MATH_FIDX_TO_RAD(fidx));
}
inline f32 TanDeg(f32 deg) {
    return TanFIdx(NW4R_MATH_DEG_TO_FIDX(deg));
}
inline f32 TanRad(f32 rad) {
    return TanFIdx(NW4R_MATH_RAD_TO_FIDX(rad));
}

/**
 * @~english @brief Simultaneously finds the sine and cosine of a given value by
 * table lookup.
 * @~japanese @brief 指定した値の正弦と余弦を同時にテーブル引きで求める。
 *
 * @~english @param[out] pSin Pointer to buffer storing sine
 * @~japanese @param[out] pSin 正弦を格納するバッファへのポインタ
 * @~english @param[out] pCos Pointer to buffer storing cosine
 * @~japanese @param[out] pCos 余弦を格納するバッファへのポインタ
 * @~english @param[in] fidx An angle in units of 1/256th of a circle
 * @~japanese @param[in] fidx 1円周を256とする角度
 */
void SinCosFIdx(f32* pSin, f32* pCos, f32 fidx);

inline void SinCosDeg(f32* pSin, f32* pCos, f32 deg) {
    return SinCosFIdx(pSin, pCos, NW4R_MATH_DEG_TO_FIDX(deg));
}
inline void SinCosRad(f32* pSin, f32* pCos, f32 rad) {
    return SinCosFIdx(pSin, pCos, NW4R_MATH_RAD_TO_FIDX(rad));
}

/**
 * @~english @brief Finds the arctangent of the given value by table lookup.
 * @~japanese @brief 指定した値の逆正接をテーブル引きで求める。
 *
 * @~english @param x Value to find arctangent for
 * @~japanese @param x 逆正接を求める値
 * @~english @return The arctangent in units of 1/256th of a circle
 * @~japanese @return 1円周を256とする角度で逆正接の値
 */
f32 AtanFIdx(f32 x);

inline f32 AtanDeg(f32 x) {
    return NW4R_MATH_FIDX_TO_DEG(AtanFIdx(x));
}
inline f32 AtanRad(f32 x) {
    return NW4R_MATH_FIDX_TO_RAD(AtanFIdx(x));
}

/**
 * @~english @brief Finds the arctangent of the given tangent by looking it up
 * in a table.
 * @~japanese @brief 指定した正接の逆正接をテーブル引きで求める。
 *
 * @~english @param y Numerator of tangent
 * @~japanese @param y 正接の分母
 * @~english @param x Denominator of tangent
 * @~japanese @param x 正接の分子
 * @~english @return The arctangent in units of 1/256th of a circle
 * @~japanese @return 1円周を256とする角度で逆正接の値
 */
f32 Atan2FIdx(f32 y, f32 x);

inline f32 Atan2Deg(f32 y, f32 x) {
    return NW4R_MATH_FIDX_TO_DEG(Atan2FIdx(y, x));
}
inline f32 Atan2Rad(f32 y, f32 x) {
    return NW4R_MATH_FIDX_TO_RAD(Atan2FIdx(y, x));
}

} // namespace math
} // namespace nw4r

#endif
