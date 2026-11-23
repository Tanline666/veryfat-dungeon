#include <nw4r/lyt.h>
#include <nw4r/math.h>
#include <nw4r/ut.h>

#include <revolution/GX.h>

#include <cstring>

namespace nw4r {
namespace lyt {
namespace detail {

/******************************************************************************
 *
 * Utility functions
 *
 ******************************************************************************/
bool EqualsResName(const char* pLhs, const char* pRhs) {
    return std::strncmp(pLhs, pRhs, NW4R_LYT_RES_NAME_LEN) == 0;
}

bool EqualsMaterialName(const char* pLhs, const char* pRhs) {
    return std::strncmp(pLhs, pRhs, NW4R_LYT_MATERIAL_NAME_LEN) == 0;
}

bool TestFileHeader(const res::BinaryFileHeader& rHeader) {
    return rHeader.byteOrder == NW4R_BYTEORDER_BIG;
}

bool TestFileHeader(const res::BinaryFileHeader& rHeader, u32 signature) {
    return GetSignatureInt(rHeader.signature) == signature &&
           TestFileHeader(rHeader);
}

/******************************************************************************
 *
 * TexCoordAry
 *
 ******************************************************************************/
TexCoordAry::TexCoordAry() : mCap(0), mNum(0), mpData(NULL) {}

void TexCoordAry::Free() {
    if (mpData) {
        const u32 coordNum = mCap;
        Layout::DeleteArray<math::VEC2>(&mpData[0][0],
                                        VERTEXCOLOR_MAX * coordNum);
        mpData = NULL;

        mCap = 0;
        mNum = 0;
    }
}

void TexCoordAry::Reserve(u8 num) {
    NW4R_ASSERT(num <= GX_MAX_TEXMAP, 82);

    if (mCap < num) {
        Free();

        const u32 coordNum = num;
        math::VEC2* const pVecAry =
            Layout::NewArray<math::VEC2>(VERTEXCOLOR_MAX * coordNum);

        mpData = reinterpret_cast<TexCoord>(pVecAry);

        if (mpData) {
            mCap = num;
        }
    }
}

void TexCoordAry::SetSize(u8 num) {
    if (mpData != NULL && num <= mCap) {
        // clang-format off
        static const math::VEC2 pCoords[] = {
            math::VEC2(0.0f, 0.0f),
            math::VEC2(1.0f, 0.0f),
            math::VEC2(0.0f, 1.0f),
            math::VEC2(1.0f, 1.0f)
        };
        // clang-format on

        for (int j = mNum; j < num; j++) {
            for (int i = 0; i < VERTEXCOLOR_MAX; i++) {
                mpData[j][i] = pCoords[i];
            }
        }

        mNum = num;
    }
}

void TexCoordAry::Copy(const void* pSrc, u8 num) {
    mNum = ut::Max<u8>(mNum, num);
    const math::VEC2(*src)[VERTEXCOLOR_MAX] =
        reinterpret_cast<ConstTexCoord>(pSrc);

    for (int j = 0; j < num; j++) {
        for (int i = 0; i < VERTEXCOLOR_MAX; i++) {
            mpData[j][i] = src[j][i];
        }
    }
}

/******************************************************************************
 *
 * Utility functions
 *
 ******************************************************************************/
bool IsModulateVertexColor(ut::Color* pColors, u8 glbAlpha) {
    if (glbAlpha != 255) {
        return true;
    }

    if (pColors != NULL && (pColors[VERTEXCOLOR_LT] != ut::Color::WHITE ||
                            pColors[VERTEXCOLOR_RT] != ut::Color::WHITE ||
                            pColors[VERTEXCOLOR_LB] != ut::Color::WHITE ||
                            pColors[VERTEXCOLOR_RB] != ut::Color::WHITE)) {
        return true;
    }

    return false;
}

ut::Color MultipleAlpha(ut::Color color, u8 alpha) {
    ut::Color result = color;

    if (alpha != 255) {
        result.a = color.a * alpha / 255;
    }

    return result;
}

void MultipleAlpha(ut::Color* pDst, const ut::Color* pSrc, u8 alpha) {
    for (int i = 0; i < VERTEXCOLOR_MAX; i++) {
        pDst[i] = MultipleAlpha(pSrc[i], alpha);
    }
}

void SetVertexFormat(bool modulate, u8 numCoord) {
    GXClearVtxDesc();

    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);

    if (modulate) {
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    }

    for (int i = 0; i < numCoord; i++) {
        GXSetVtxDesc(static_cast<GXAttr>(GX_VA_TEX0 + i), GX_DIRECT);
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);

    if (modulate) {
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    }

    for (int i = 0; i < numCoord; i++) {
        GXSetVtxAttrFmt(GX_VTXFMT0, static_cast<GXAttr>(GX_VA_TEX0 + i),
                        GX_TEX_ST, GX_F32, 0);
    }
}

void DrawQuad(const math::VEC2& basePt, const Size& size, u8 texCoordNum,
              const math::VEC2 (*texCoords)[VERTEXCOLOR_MAX],
              const ut::Color* vtxColors) {

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        GXPosition2f32(basePt.x, basePt.y);
        if (vtxColors != NULL) {
            GXColor1u32(vtxColors[VERTEXCOLOR_LT]);
        }
        for (int i = 0; i < texCoordNum; i++) {
            GXTexCoord2f32(texCoords[i][VERTEXCOLOR_LT].x,
                           texCoords[i][VERTEXCOLOR_LT].y);
        }

        GXPosition2f32(basePt.x + size.width, basePt.y);
        if (vtxColors != NULL) {
            GXColor1u32(vtxColors[VERTEXCOLOR_RT]);
        }
        for (int i = 0; i < texCoordNum; i++) {
            GXTexCoord2f32(texCoords[i][VERTEXCOLOR_RT].x,
                           texCoords[i][VERTEXCOLOR_RT].y);
        }

        GXPosition2f32(basePt.x + size.width, basePt.y - size.height);
        if (vtxColors != NULL) {
            GXColor1u32(vtxColors[VERTEXCOLOR_RB]);
        }
        for (int i = 0; i < texCoordNum; i++) {
            GXTexCoord2f32(texCoords[i][VERTEXCOLOR_RB].x,
                           texCoords[i][VERTEXCOLOR_RB].y);
        }

        GXPosition2f32(basePt.x, basePt.y - size.height);
        if (vtxColors != NULL) {
            GXColor1u32(vtxColors[VERTEXCOLOR_LB]);
        }
        for (int i = 0; i < texCoordNum; i++) {
            GXTexCoord2f32(texCoords[i][VERTEXCOLOR_LB].x,
                           texCoords[i][VERTEXCOLOR_LB].y);
        }
    }
    GXEnd();
}

void DrawQuad(const math::VEC2& basePt, const Size& size, u8 texCoordNum,
              const math::VEC2 (*texCoords)[VERTEXCOLOR_MAX],
              const ut::Color* vtxColors, u8 alpha) {

    ut::Color wkVtxColors[VERTEXCOLOR_MAX];

    if (vtxColors) {
        MultipleAlpha(wkVtxColors, vtxColors, alpha);
    }

    DrawQuad(basePt, size, texCoordNum, texCoords,
             vtxColors ? wkVtxColors : NULL);
}

} // namespace detail
} // namespace lyt
} // namespace nw4r
