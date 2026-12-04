#include <nw4r/lyt.h>

/******************************************************************************
 *
 * Texture-flip implementation
 *
 ******************************************************************************/
namespace {

using namespace nw4r;
using namespace nw4r::lyt;

/******************************************************************************
 * TextureFlipType
 ******************************************************************************/
enum TextureFlipType {
    TEXTUREFLIP_NONE,
    TEXTUREFLIP_H,
    TEXTUREFLIP_V,
    TEXTUREFLIP_90,
    TEXTUREFLIP_180,
    TEXTUREFLIP_270,

    TEXTUREFLIP_MAX
};

/******************************************************************************
 * TextureFlipIndex
 ******************************************************************************/
enum TextureFlipIndex {
    FLIPINDEX_X,
    FLIPINDEX_Y,

    FLIPINDEX_MAX
};

/******************************************************************************
 * TextureFlipInfo
 ******************************************************************************/
struct TextureFlipInfo {
    u8 coords[VERTEXCOLOR_MAX][FLIPINDEX_MAX]; // at 0x0
    u8 idx[FLIPINDEX_MAX];                     // at 0x8
};

// @typo
TextureFlipInfo& GetTexutreFlipInfo(u8 textureFlip) {
    NW4R_ASSERT(textureFlip < TEXTUREFLIP_MAX, 46);

    static TextureFlipInfo flipInfos[TEXTUREFLIP_MAX] = {
        {{{0, 0}, {1, 0}, {0, 1}, {1, 1}}, {0, 1}}, // TEXTUREFLIP_NONE
        {{{1, 0}, {0, 0}, {1, 1}, {0, 1}}, {0, 1}}, // TEXTUREFLIP_H
        {{{0, 1}, {1, 1}, {0, 0}, {1, 0}}, {0, 1}}, // TEXTUREFLIP_V
        {{{0, 1}, {0, 0}, {1, 1}, {1, 0}}, {1, 0}}, // TEXTUREFLIP_90
        {{{1, 1}, {0, 1}, {1, 0}, {0, 0}}, {0, 1}}, // TEXTUREFLIP_180
        {{{1, 0}, {1, 1}, {0, 0}, {0, 1}}, {1, 0}}, // TEXTUREFLIP_270
    };

    return flipInfos[textureFlip];
}

/******************************************************************************
 * Top-left frame
 ******************************************************************************/
void GetLTFrameSize(math::VEC2* pPoint, Size* pSize, const math::VEC2& basePt,
                    const Size& rWindowSize, const WindowFrameSize& frameSize) {

    *pPoint = basePt;

    pSize->width = rWindowSize.width - frameSize.r;
    pSize->height = frameSize.t;
}

void GetLTTexCoord(math::VEC2* texCds, const Size& polSize, const Size& texSize,
                   u8 textureFlip) {

    const TextureFlipInfo& rInfo = GetTexutreFlipInfo(textureFlip);

    int ix = rInfo.idx[FLIPINDEX_X];
    int iy = rInfo.idx[FLIPINDEX_Y];

    math::VEC2 tSz(texSize.width, texSize.height);

    texCds[VERTEXCOLOR_LT][ix] = texCds[VERTEXCOLOR_LB][ix] =
        rInfo.coords[VERTEXCOLOR_LT][ix];

    texCds[VERTEXCOLOR_LT][iy] = texCds[VERTEXCOLOR_RT][iy] =
        rInfo.coords[VERTEXCOLOR_LT][iy];

    // clang-format off
    texCds[VERTEXCOLOR_RB][ix] = texCds[VERTEXCOLOR_RT][ix] =
        rInfo.coords[VERTEXCOLOR_LT][ix] + polSize.width /
        ((rInfo.coords[VERTEXCOLOR_RT][ix] - rInfo.coords[VERTEXCOLOR_LT][ix]) * tSz[ix]);
    
    texCds[VERTEXCOLOR_RB][iy] = texCds[VERTEXCOLOR_LB][iy] =
        rInfo.coords[VERTEXCOLOR_LT][iy] + polSize.height /
        ((rInfo.coords[VERTEXCOLOR_LB][iy] - rInfo.coords[VERTEXCOLOR_LT][iy]) * tSz[iy]);
    // clang-format on
}

/******************************************************************************
 * Top-right frame
 ******************************************************************************/
void GetRTFrameSize(math::VEC2* pPoint, Size* pSize, const math::VEC2& basePt,
                    const Size& rWindowSize, const WindowFrameSize& frameSize) {

    *pPoint = math::VEC2(basePt.x + rWindowSize.width - frameSize.r, basePt.y);

    pSize->width = frameSize.r;
    pSize->height = rWindowSize.height - frameSize.b;
}

void GetRTTexCoord(math::VEC2* texCds, const Size& polSize, const Size& texSize,
                   u8 textureFlip) {

    const TextureFlipInfo& rInfo = GetTexutreFlipInfo(textureFlip);

    int ix = rInfo.idx[FLIPINDEX_X];
    int iy = rInfo.idx[FLIPINDEX_Y];

    math::VEC2 tSz(texSize.width, texSize.height);

    texCds[VERTEXCOLOR_RT][ix] = texCds[VERTEXCOLOR_RB][ix] =
        rInfo.coords[VERTEXCOLOR_RT][ix];

    texCds[VERTEXCOLOR_RT][iy] = texCds[VERTEXCOLOR_LT][iy] =
        rInfo.coords[VERTEXCOLOR_RT][iy];

    // clang-format off
    texCds[VERTEXCOLOR_LB][ix] = texCds[VERTEXCOLOR_LT][ix] =
        rInfo.coords[VERTEXCOLOR_RT][ix] + polSize.width /
        ((rInfo.coords[VERTEXCOLOR_LT][ix] - rInfo.coords[VERTEXCOLOR_RT][ix]) * tSz[ix]);
    
    texCds[VERTEXCOLOR_LB][iy] = texCds[VERTEXCOLOR_RB][iy] =
        rInfo.coords[VERTEXCOLOR_RT][iy] + polSize.height /
        ((rInfo.coords[VERTEXCOLOR_RB][iy] - rInfo.coords[VERTEXCOLOR_RT][iy]) * tSz[iy]);
    // clang-format on
}

/******************************************************************************
 * Bottom-left frame
 ******************************************************************************/
void GetLBFrameSize(math::VEC2* pPt, Size* pSize, const math::VEC2& basePt,
                    const Size& winSize, const WindowFrameSize& frameSize) {

    *pPt = math::VEC2(basePt.x, basePt.y - frameSize.t);

    pSize->width = frameSize.l;
    pSize->height = winSize.height - frameSize.t;
}

void GetLBTexCoord(math::VEC2* texCds, const Size& polSize, const Size& texSize,
                   u8 textureFlip) {

    const TextureFlipInfo& rInfo = GetTexutreFlipInfo(textureFlip);

    int ix = rInfo.idx[FLIPINDEX_X];
    int iy = rInfo.idx[FLIPINDEX_Y];

    math::VEC2 tSz(texSize.width, texSize.height);

    texCds[VERTEXCOLOR_LB][ix] = texCds[VERTEXCOLOR_LT][ix] =
        rInfo.coords[VERTEXCOLOR_LB][ix];

    texCds[VERTEXCOLOR_LB][iy] = texCds[VERTEXCOLOR_RB][iy] =
        rInfo.coords[VERTEXCOLOR_LB][iy];

    // clang-format off
    texCds[VERTEXCOLOR_RT][ix] = texCds[VERTEXCOLOR_RB][ix] =
        rInfo.coords[VERTEXCOLOR_LB][ix] + polSize.width /
        ((rInfo.coords[VERTEXCOLOR_RB][ix] - rInfo.coords[VERTEXCOLOR_LB][ix]) * tSz[ix]);
    
    texCds[VERTEXCOLOR_RT][iy] = texCds[VERTEXCOLOR_LT][iy] =
        rInfo.coords[VERTEXCOLOR_LB][iy] + polSize.height / 
        ((rInfo.coords[VERTEXCOLOR_LT][iy] - rInfo.coords[VERTEXCOLOR_LB][iy]) * tSz[iy]);
    // clang-format on
}

/******************************************************************************
 * Bottom-right frame
 ******************************************************************************/
void GetRBFrameSize(math::VEC2* pPoint, Size* pSize, const math::VEC2& basePt,
                    const Size& rWindowSize, const WindowFrameSize& frameSize) {

    *pPoint = math::VEC2(basePt.x + frameSize.l,
                         basePt.y - rWindowSize.height + frameSize.b);

    pSize->width = rWindowSize.width - frameSize.l;
    pSize->height = frameSize.b;
}

void GetRBTexCoord(math::VEC2* texCds, const Size& polSize, const Size& texSize,
                   u8 textureFlip) {

    const TextureFlipInfo& rInfo = GetTexutreFlipInfo(textureFlip);

    int ix = rInfo.idx[FLIPINDEX_X];
    int iy = rInfo.idx[FLIPINDEX_Y];

    math::VEC2 tSz(texSize.width, texSize.height);

    texCds[VERTEXCOLOR_RB][ix] = texCds[VERTEXCOLOR_RT][ix] =
        rInfo.coords[VERTEXCOLOR_RB][ix];

    texCds[VERTEXCOLOR_RB][iy] = texCds[VERTEXCOLOR_LB][iy] =
        rInfo.coords[VERTEXCOLOR_RB][iy];

    // clang-format off
    texCds[VERTEXCOLOR_LT][ix] = texCds[VERTEXCOLOR_LB][ix] =
        rInfo.coords[VERTEXCOLOR_RB][ix] + polSize.width /
        ((rInfo.coords[VERTEXCOLOR_LB][ix] - rInfo.coords[VERTEXCOLOR_RB][ix]) * tSz[ix]);

    texCds[VERTEXCOLOR_LT][iy] = texCds[VERTEXCOLOR_RT][iy] =
        rInfo.coords[VERTEXCOLOR_RB][iy] + polSize.height /
        ((rInfo.coords[VERTEXCOLOR_RT][iy] - rInfo.coords[VERTEXCOLOR_RB][iy]) * tSz[iy]);
    // clang-format on
}

} // namespace

namespace nw4r {
namespace lyt {

NW4R_UT_RTTI_DEF_DERIVED(Window, Pane);

Window::Frame::~Frame() {
    Layout::DeleteObj(pMaterial);
}

/******************************************************************************
 *
 * Window
 *
 ******************************************************************************/
Window::Window(const res::Window* pBlock, const ResBlockSet& resBlockSet)
    : Pane(pBlock) {

    const res::WindowContent* const pResContent =
        detail::ConvertOffsToPtr<res::WindowContent>(pBlock,
                                                     pBlock->contentOffset);
    const u8 texCoordNum = ut::Min(pResContent->texCoordNum, u8(GX_MAX_TEXMAP));

    InitContent(texCoordNum);
    mContentInflation = pBlock->inflation;

    const u32* const matOffsTbl = detail::ConvertOffsToPtr<u32>(
        resBlockSet.pMaterialList, sizeof(*resBlockSet.pMaterialList));

    for (int i = 0; i < VERTEXCOLOR_MAX; i++) {
        mContent.vtxColors[i] = pResContent->vtxCols[i];
    }

    if (texCoordNum > 0) {
        if (!mContent.texCoordAry.IsEmpty()) {
            mContent.texCoordAry.Copy(
                reinterpret_cast<const char*>(pResContent) +
                    sizeof(*pResContent),
                texCoordNum);
        }
    }

    {
        const res::Material* const pResMaterial =
            detail::ConvertOffsToPtr<res::Material>(
                resBlockSet.pMaterialList,
                matOffsTbl[pResContent->materialIdx]);
        mpMaterial = Layout::NewObj<Material>(pResMaterial, resBlockSet);
    }

    mFrameNum = 0;
    mFrames = NULL;

    if (pBlock->frameNum > 0) {
        InitFrame(pBlock->frameNum);

        const u32* const frameOffsetTable = detail::ConvertOffsToPtr<u32>(
            pBlock, pBlock->frameOffsetTableOffset);
        for (int i = 0; i < mFrameNum; ++i) {
            const res::WindowFrame* const pResWindowFrame =
                detail::ConvertOffsToPtr<res::WindowFrame>(pBlock,
                                                           frameOffsetTable[i]);
            mFrames[i].textureFlip = pResWindowFrame->textureFlip;

            const res::Material* const pResMaterial =
                detail::ConvertOffsToPtr<res::Material>(
                    resBlockSet.pMaterialList,
                    matOffsTbl[pResWindowFrame->materialIdx]);
            mFrames[i].pMaterial =
                Layout::NewObj<Material>(pResMaterial, resBlockSet);
        }
    }
}

void Window::InitContent(u8 texNum) {
    if (texNum > 0) {
        ReserveTexCoord(texNum);
    }
}

void Window::InitFrame(u8 frameNum) {
    mFrameNum = 0;
    mFrames = Layout::NewArray<Frame>(frameNum);
    if (mFrames) {
        mFrameNum = frameNum;
    }
}

Window::~Window() {
    Layout::DeleteArray(mFrames, mFrameNum);

    if (mpMaterial && !mpMaterial->IsUserAllocated()) {
        Layout::DeleteObj(mpMaterial);
        mpMaterial = 0;
    }

    mContent.texCoordAry.Free();
}

void Window::ReserveTexCoord(u8 num) {
    mContent.texCoordAry.Reserve(num);
}

Material* Window::FindMaterialByName(const char* findName, bool bRecursive) {
    if (mpMaterial != NULL &&
        detail::EqualsMaterialName(mpMaterial->GetName(), findName)) {

        return mpMaterial;
    }

    for (int i = 0; i < mFrameNum; i++) {
        if (detail::EqualsMaterialName(mFrames[i].pMaterial->GetName(),
                                       findName)) {

            return mFrames[i].pMaterial;
        }
    }

    if (bRecursive) {
        NW4R_UT_LINKLIST_FOREACH (it, mChildList, {
            Material* pMat = it->FindMaterialByName(findName, bRecursive);
            
            if (pMat != NULL) {
                return pMat;
            }
        })
    }

    return NULL;
}

ut::Color Window::GetVtxColor(u32 idx) const {
    return mContent.vtxColors[idx];
}

void Window::SetVtxColor(u32 idx, ut::Color color) {
    mContent.vtxColors[idx] = color;
}

u8 Window::GetVtxColorElement(u32 idx) const {
    return detail::GetVtxColorElement(mContent.vtxColors, idx);
}

void Window::SetVtxColorElement(u32 idx, u8 value) {
    detail::SetVtxColorElement(mContent.vtxColors, idx, value);
}

void Window::DrawSelf(const DrawInfo& drawInfo) {
    LoadMtx(drawInfo);

    WindowFrameSize frameSize = GetFrameSize(mFrameNum, mFrames);
    math::VEC2 basePt = GetVtxPos();
    DrawContent(basePt, frameSize, mGlbAlpha);

    switch (mFrameNum) {
    case 1: {
        DrawFrame(basePt, mFrames[WINDOWFRAME_LT], frameSize, mGlbAlpha);
        break;
    }

    case 4: {
        DrawFrame4(basePt, mFrames, frameSize, mGlbAlpha);
        break;
    }

    case 8: {
        DrawFrame8(basePt, mFrames, frameSize, mGlbAlpha);
        break;
    }
    }
}

void Window::AnimateSelf(u32 option) {
    Pane::AnimateSelf(option);

    if (IsVisible() || !(option & ANIMOPTION_SKIP_INVISIBLE)) {
        for (int i = 0; i < mFrameNum; i++) {
            mFrames[i].pMaterial->Animate();
        }
    }
}

void Window::UnbindAnimationSelf(AnimTransform* pAnimTrans) {
    for (int i = 0; i < mFrameNum; i++) {
        mFrames[i].pMaterial->UnbindAnimation(pAnimTrans);
    }

    Pane::UnbindAnimationSelf(pAnimTrans);
}

void Window::DrawContent(const math::VEC2& basePt,
                         const WindowFrameSize& frameSize, u8 alpha) {

    bool useVtxColor = mpMaterial->SetupGX(
        detail::IsModulateVertexColor(mContent.vtxColors, alpha), alpha);

    detail::SetVertexFormat(useVtxColor, mContent.texCoordAry.GetSize());

    // clang-format off
    detail::DrawQuad(
        math::VEC2(basePt.x + frameSize.l - mContentInflation.l,
                   basePt.y - frameSize.t + mContentInflation.t),

        Size(mSize.width - frameSize.l + mContentInflation.l - frameSize.r + mContentInflation.r,
             mSize.height - frameSize.t + mContentInflation.t - frameSize.b + mContentInflation.b),

        mContent.texCoordAry.GetSize(),
        mContent.texCoordAry.GetArray(),
        
        useVtxColor ? mContent.vtxColors : NULL,
        alpha);
    // clang-format on
}

void Window::DrawFrame(const math::VEC2& basePt, const Frame& frame,
                       const WindowFrameSize& frameSize, u8 alpha) {

    if (frame.pMaterial->GetTextureNum() == 0) {
        return;
    }

    bool bUseVtxCol = frame.pMaterial->SetupGX(
        detail::IsModulateVertexColor(NULL, alpha), alpha);

    detail::SetVertexFormat(bUseVtxCol, 1);

    Size texSize = detail::GetTextureSize(frame.pMaterial, 0);
    ut::Color vtxColors[VERTEXCOLOR_MAX];
    math::VEC2 texCds[1][4];

    math::VEC2 polPt;
    Size polSize;

#define DRAW_FRAME(FRAME, FLIP)                                                \
    Get##FRAME##FrameSize(&polPt, &polSize, basePt, mSize, frameSize);         \
    Get##FRAME##TexCoord(texCds[0], polSize, texSize, FLIP);                   \
                                                                               \
    detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : NULL, \
                     alpha);

    DRAW_FRAME(LT, TEXTUREFLIP_NONE);
    DRAW_FRAME(RT, TEXTUREFLIP_H);
    DRAW_FRAME(RB, TEXTUREFLIP_180);
    DRAW_FRAME(LB, TEXTUREFLIP_V);

#undef DRAW_FRAME
}

void Window::DrawFrame4(const math::VEC2& basePt, const Frame* frames,
                        const WindowFrameSize& frameSize, u8 alpha) {

    ut::Color vtxColors[VERTEXCOLOR_MAX];
    math::VEC2 texCoords[1][4];

    math::VEC2 point;
    Size size;

    bool modVtxColor = detail::IsModulateVertexColor(NULL, alpha);

#define DRAW_FRAME(FRAME)                                                      \
    if (frames[WINDOWFRAME_##FRAME].pMaterial->GetTextureNum() > 0) {          \
        bool useVtxColor = frames[WINDOWFRAME_##FRAME].pMaterial->SetupGX(     \
            modVtxColor, alpha);                                               \
                                                                               \
        Get##FRAME##FrameSize(&point, &size, basePt, mSize, frameSize);        \
                                                                               \
        Get##FRAME##TexCoord(                                                  \
            texCoords[0], size,                                                \
            detail::GetTextureSize(frames[WINDOWFRAME_##FRAME].pMaterial, 0),  \
            frames[WINDOWFRAME_##FRAME].textureFlip);                          \
                                                                               \
        detail::SetVertexFormat(useVtxColor, 1);                               \
        detail::DrawQuad(point, size, 1, texCoords,                            \
                         useVtxColor ? vtxColors : NULL, alpha);               \
    }

    DRAW_FRAME(LT);
    DRAW_FRAME(RT);
    DRAW_FRAME(RB);
    DRAW_FRAME(LB);

#undef DRAW_FRAME
}

void Window::DrawFrame8(const math::VEC2& basePt, const Frame* frames,
                        const WindowFrameSize& frameSize, u8 alpha) {

    ut::Color vtxColors[VERTEXCOLOR_MAX];
    math::VEC2 texCoords[1][4];

    Size size;

    bool modVtxColor = detail::IsModulateVertexColor(NULL, alpha);

#define DRAW_FRAME_EX(FRAME, TEXCOORD, SIZE, POINT)                            \
    if (frames[WINDOWFRAME_##FRAME].pMaterial->GetTextureNum() > 0) {          \
        bool useVtxColor = frames[WINDOWFRAME_##FRAME].pMaterial->SetupGX(     \
            modVtxColor, alpha);                                               \
                                                                               \
        size = SIZE;                                                           \
                                                                               \
        Get##TEXCOORD##TexCoord(                                               \
            texCoords[0], size,                                                \
            detail::GetTextureSize(frames[WINDOWFRAME_##FRAME].pMaterial, 0),  \
            frames[WINDOWFRAME_##FRAME].textureFlip);                          \
                                                                               \
        detail::SetVertexFormat(useVtxColor, 1);                               \
        detail::DrawQuad(POINT, size, 1, texCoords,                            \
                         useVtxColor ? vtxColors : NULL, alpha);               \
    }

#define DRAW_FRAME(FRAME, SIZE, POINT) DRAW_FRAME_EX(FRAME, FRAME, SIZE, POINT)

    // clang-format off
    DRAW_FRAME(LT,
               Size(frameSize.l,
                    frameSize.t),
               basePt);

    DRAW_FRAME_EX(T, LT,
               Size(mSize.width - frameSize.l - frameSize.r,
                    frameSize.t),
               math::VEC2(basePt.x + frameSize.l,
                          basePt.y));

    DRAW_FRAME(RT,
               Size(frameSize.r,
                    frameSize.t),
               math::VEC2(basePt.x + mSize.width - frameSize.r,
                          basePt.y));

    DRAW_FRAME_EX(R, RT,
               Size(frameSize.r,
                    mSize.height - frameSize.t - frameSize.b),
               math::VEC2(basePt.x + mSize.width - frameSize.r,
                          basePt.y - frameSize.t));

    DRAW_FRAME(RB,
               Size(frameSize.r,
                    frameSize.b),
               math::VEC2(basePt.x + mSize.width - frameSize.r,
                          basePt.y - mSize.height + frameSize.b));

    DRAW_FRAME_EX(B, RB,
               Size(mSize.width - frameSize.l - frameSize.r,
                    frameSize.b),
               math::VEC2(basePt.x + frameSize.l,
                          basePt.y - mSize.height + frameSize.b));

    DRAW_FRAME(LB,
               Size(frameSize.l,
                    frameSize.b),
               math::VEC2(basePt.x,
                          basePt.y - mSize.height + frameSize.b));

    DRAW_FRAME_EX(L, LB,
               Size(frameSize.l,
                    mSize.height - frameSize.t - frameSize.b),
               math::VEC2(basePt.x,
                          basePt.y - frameSize.t));
    // clang-format on

#undef DRAW_FRAME
#undef DRAW_FRAME_EX
}

const WindowFrameSize Window::GetFrameSize(u8 frameNum, const Frame* frames) {
    WindowFrameSize ret = {0.0f, 0.0f, 0.0f, 0.0f};

    switch (frameNum) {
    case 1: {
        Size texSize =
            detail::GetTextureSize(frames[WINDOWFRAME_LT].pMaterial, 0);
        ret.l = texSize.width;
        ret.t = texSize.height;
        ret.r = texSize.width;
        ret.b = texSize.height;
    } break;
    case 4:
    case 8: {
        Size texSize =
            detail::GetTextureSize(frames[WINDOWFRAME_LT].pMaterial, 0);
        ret.l = texSize.width;
        ret.t = texSize.height;
        texSize = detail::GetTextureSize(frames[WINDOWFRAME_RB].pMaterial, 0);
        ret.r = texSize.width;
        ret.b = texSize.height;
    } break;
    }

    return ret;
}

u8 Window::GetMaterialNum() const {
    return u8(1 + mFrameNum);
}

Material* Window::GetMaterial(u32 idx) const {
    NW4R_WARNING(idx < GetMaterialNum(), 867,
                 "idx >= GetMaterialNum() : %d >= %d", idx, GetMaterialNum());

    return idx == 0 ? GetContentMaterial() : GetFrameMaterial(idx - 1);
}

Material* Window::GetFrameMaterial(u32 idx) const {
    if (idx >= mFrameNum) {
        return NULL;
    }

    return mFrames[idx].pMaterial;
}

Material* Window::GetContentMaterial() const {
    return GetMaterial();
}

} // namespace lyt
} // namespace nw4r
