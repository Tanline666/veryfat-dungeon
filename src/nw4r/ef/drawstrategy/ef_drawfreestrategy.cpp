#include <nw4r/ef.h>
#include <nw4r/math.h>

#include <revolution/GX.h>

namespace nw4r {
namespace ef {

static inline bool texEnable(int flags) {
    return (flags & 1) != NULL;
}

static math::MTX34 CalcLocalTransform(f32 px, f32 py, f32 sx, f32 sy,
                                      const nw4r::math::MTX34& rRot);

static math::MTX34 CalcRotate(Particle* pParticle, u8 axis);

static u8 free_tex0_u8[] = {0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x01};

DrawFreeStrategy::DrawFreeStrategy() {}

#if defined(DEBUG)
#define DUMMY_NRM
static s8 nrm_s8[] ALIGN(32) = {0};
#define SEND_DUMMY_NRM GXNormal1x8(0);
#else
#define SEND_DUMMY_NRM
#endif

static void DrawQuad(const math::MTX34& m, const math::_VEC3* p, int flags) {

    NW4R_POINTER_ASSERT(p, 88);

    math::VEC3 p0, p1, p2, p3;

    math::VEC3Transform(&p0, &m, static_cast<const math::VEC3*>(&p[0]));
    math::VEC3Transform(&p1, &m, static_cast<const math::VEC3*>(&p[1]));
    math::VEC3Transform(&p2, &m, static_cast<const math::VEC3*>(&p[2]));
    math::VEC3Transform(&p3, &m, static_cast<const math::VEC3*>(&p[3]));

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        GXPosition(p0);
        SEND_DUMMY_NRM;
        if (texEnable(flags)) {
            GXTexCoord1x8(0);
        }

        GXPosition(p1);
        SEND_DUMMY_NRM;
        if (texEnable(flags)) {
            GXTexCoord1x8(1);
        }

        GXPosition(p2);
        SEND_DUMMY_NRM;
        if (texEnable(flags)) {
            GXTexCoord1x8(2);
        }

        GXPosition(p3);
        SEND_DUMMY_NRM;
        if (texEnable(flags)) {
            GXTexCoord1x8(3);
        }
    }
    GXEnd();
}

static inline math::MTX34 CalcRotate(Particle* pp, u8 typeAxis) {
    NW4R_POINTER_ASSERT(pp, 136);

    math::VEC3 particleRotate;
    pp->Draw_GetRotate(&particleRotate);

    f32 sx, cx;
    f32 sy, cy;
    f32 sz, cz;

    switch (typeAxis) {
    case EmitterDrawSetting::ROTATE_AXIS_X:
        PSSinCosRad(&sx, &cx, particleRotate.x);
        // clang-format off
        return math::MTX34(1.0f, 0.0f, 0.0f, 0.0f,
                           0.0f, cx, -sx, 0.0f,
                           0.0f, sx, cx, 0.0f);
        // clang-format on

    case EmitterDrawSetting::ROTATE_AXIS_Y:
        PSSinCosRad(&sy, &cy, particleRotate.y);
        // clang-format off
        return math::MTX34(cy, 0.0f, sy, 0.0f,
                           0.0f, 1.0f, 0.0f, 0.0f,
                           -sy, 0.0f, cy, 0.0f);
        // clang-format on

    case EmitterDrawSetting::ROTATE_AXIS_Z:
        PSSinCosRad(&sz, &cz, particleRotate.z);
        // clang-format off
        return math::MTX34(cz, -sz, 0.0f, 0.0f,
                           sz, cz, 0.0f, 0.0f,
                           0.0f, 0.0f, 1.0f, 0.0f);
        // clang-format on

    case EmitterDrawSetting::ROTATE_AXIS_XYZ:
    default:
        PSSinCosRad(&sx, &cx, particleRotate.x);
        PSSinCosRad(&sy, &cy, particleRotate.y);
        PSSinCosRad(&sz, &cz, particleRotate.z);
        {
            f32 sx_m_sy = sx * sy;
            f32 cx_m_sy = cx * sy;
            // clang-format off
            return math::MTX34(cy * cz, sx_m_sy * cz - cx * sz, cx_m_sy * cz + sx * sz, 0.0f, 
                               cy * sz, sx_m_sy * sz + cx * cz, cx_m_sy * sz - sx * cz, 0.0f,
                               -sy, cy * sx, cx * cy, 0.0f);
            // clang-format on
        }
    }
}

static inline math::MTX34 CalcLocalTransform(f32 pvx, f32 pvy, f32 sx, f32 sy,
                                             const nw4r::math::MTX34& rot) {

    f32 sx_m_pvx = sx * pvx;
    f32 sy_m_pvy = sy * pvy;

    // clang-format off
    return math::MTX34(
        rot._00 * sx,  rot._01 * sy,  rot._02 * sx,  -rot._00 * sx_m_pvx - rot._01 * sy_m_pvy + pvx,
        rot._10 * sx,  rot._11 * sy,  rot._12 * sx,  -rot._10 * sx_m_pvx - rot._11 * sy_m_pvy + pvy,
        rot._20 * sx,  rot._21 * sy,  rot._22 * sx,  -rot._20 * sx_m_pvx - rot._21 * sy_m_pvy);
    // clang-format on
}

void DrawFreeStrategy::Draw(const DrawInfo& drawInfo, ParticleManager* pm) {
    NW4R_POINTER_ASSERT(pm, 200);

    InitGraphics(drawInfo, pm);

    NW4R_POINTER_ASSERT(pm->mResource, 204);
    const EmitterDrawSetting& ed = *pm->mResource->GetEmitterDrawSetting();
    NW4R_POINTER_ASSERT(&ed, 206);

    int flags = 0;
    flags |= (mNumTexmap > 0) ? 1 : 0;

    {
        nw4r::math::MTX34 mtxM;
        pm->CalcGlobalMtx(&mtxM);
        nw4r::math::MTX34 mtxVM;
        drawInfo.GetViewMtxCooked(&mtxVM);
        nw4r::math::MTX34Mult(&mtxVM, &mtxVM, &mtxM);
        GXLoadPosMtxImm(mtxVM, GX_PNMTX0);
    }

    f32 pvx = ed.pivotX / 100.0f;
    f32 pvy = ed.pivotY / 100.0f;

    GetFirstDrawParticleFunc getFirst = GetGetFirstDrawParticleFunc(
        ed.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    GetNextDrawParticleFunc getNext = GetGetNextDrawParticleFunc(
        ed.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    bool first = TRUE;

    for (Particle* pp = getFirst(pm); pp != NULL; pp = getNext(pm, pp)) {

        f32 sx = pp->Draw_GetSizeX();
        if (sx < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        f32 sy = pp->Draw_GetSizeY();
        if (sy < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        SetupGP(pp, ed, drawInfo, first, FALSE);
        first = FALSE;

        math::MTX34 mtxRotate = CalcRotate(pp, ed.typeAxis);
        math::MTX34 mtxLocalTransform =
            CalcLocalTransform(pvx, pvy, sx, sy, mtxRotate);

        mtxLocalTransform._03 += pp->mParameter.mPosition.x;
        mtxLocalTransform._13 += pp->mParameter.mPosition.y;
        mtxLocalTransform._23 += pp->mParameter.mPosition.z;

        // clang-format off
        static const math::_VEC3 p[] = {
            -1.0f, -1.0f, 0.0f,
            -1.0f,  1.0f, 0.0f,
             1.0f,  1.0f, 0.0f,
             1.0f, -1.0f, 0.0f
        };
        // clang-format on

        DrawQuad(mtxLocalTransform, p, flags);

        if (ed.typeOption == EmitterDrawSetting::TYPE_CMN_CROSS) {
            // clang-format off
            static const math::_VEC3 px[] = {
                0.0f, -1.0f,  1.0f,
                0.0f,  1.0f,  1.0f,
                0.0f,  1.0f, -1.0f,
                0.0f, -1.0f, -1.0f
            };
            // clang-format on

            DrawQuad(mtxLocalTransform, px, flags);
        }
    }
}

void DrawFreeStrategy::InitGraphics(const DrawInfo& drawInfo,
                                    ParticleManager* pm) {

    NW4R_POINTER_ASSERT(pm, 278);

    const EmitterDrawSetting& ed = *pm->mResource->GetEmitterDrawSetting();

    Initialize(pm, ed, drawInfo);

    GXEnableTexOffsets(GX_TEXCOORD0, TRUE, TRUE);
    GXSetArray(GX_VA_TEX0, free_tex0_u8, 2);
#if defined(DEBUG)
    GXSetArray(GX_VA_NRM, nrm_s8, 3);
#endif

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
#if defined(DEBUG)
    GXSetVtxDesc(GX_VA_NRM, GX_INDEX8);
#endif

    if (mNumTexmap > 0) {
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
#if defined(DEBUG)
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NMR_XYZ, GX_S8, 0);
#endif
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);

    GXSetCurrentMtx(GX_PNMTX0);
}

} // namespace ef
} // namespace nw4r
