#ifndef NW4R_LYT_LAYOUT_H
#define NW4R_LYT_LAYOUT_H
#include <nw4r/types_nw4r.h>

#include <nw4r/lyt/animation.h>
#include <nw4r/lyt/types.h>
#include <nw4r/ut.h>

#include <revolution/MEM.h>

namespace nw4r {
namespace lyt {

// Forward declarations
class ArcResourceAccessor;
class DrawInfo;
class GroupContainer;
class Pane;

/******************************************************************************
 *
 * OriginType
 *
 ******************************************************************************/
enum OriginType {
    ORIGINTYPE_TOPLEFT,
    ORIGINTYPE_CENTER,

    ORIGINTYPE_MAX
};

namespace res {

/******************************************************************************
 *
 * LYT1 binary layout
 *
 ******************************************************************************/
struct Layout {
    static const u32 SIGNATURE = FOURCC('l', 'y', 't', '1');

    DataBlockHeader blockHeader; // at 0x0
    u8 originType;               // at 0x8
    u8 PADDING_0x9[0xC - 0x9];   // at 0x9
    Size layoutSize;             // at 0xC
};

} // namespace res

/******************************************************************************
 *
 * Layout
 *
 ******************************************************************************/
class Layout {
public:
    static const u32 SIGNATURE = FOURCC('R', 'L', 'Y', 'T');
    static const u32 SIGNATURE_ANIMATION = FOURCC('R', 'L', 'A', 'N');

public:
    Layout();
    virtual ~Layout(); // at 0x8

    virtual bool Build(const void* pLytBinary,
                       ResourceAccessor* pAccessor); // at 0xC

    virtual AnimTransform* CreateAnimTransform(); // at 0x10
    virtual AnimTransform*
    CreateAnimTransform(const void* pAnmBinary,
                        ResourceAccessor* pAccessor); // at 0x14
    virtual AnimTransform*
    CreateAnimTransform(const AnimResource& animRes,
                        ResourceAccessor* pResAcsr); // at 0x18

    virtual void BindAnimation(AnimTransform* pAnimTrans);   // at 0x1C
    virtual void UnbindAnimation(AnimTransform* pAnimTrans); // at 0x20
    virtual void UnbindAllAnimation();                       // at 0x24
    virtual bool BindAnimationAuto(const AnimResource& animRes,
                                   ResourceAccessor* pResAcsr); // at 0x28
    virtual void SetAnimationEnable(AnimTransform* pAnimTrans,
                                    bool enable); // at 0x2C

    virtual void CalculateMtx(const DrawInfo& rInfo); // at 0x30
    virtual void Draw(const DrawInfo& rInfo);         // at 0x34
    virtual void Animate(u32 option = 0);             // at 0x38

    virtual void SetTagProcessor(ut::WideTagProcessor* pProcessor); // at 0x3C

    const ut::Rect GetLayoutRect() const;

    Pane* GetRootPane() const {
        return mpRootPane;
    }

    GroupContainer* GetGroupContainer() const {
        return mpGroupContainer;
    }

    static MEMAllocator* GetAllocator() {
        return mspAllocator;
    }
    static void SetAllocator(MEMAllocator* pAllocator) {
        mspAllocator = pAllocator;
    }

    static void* AllocMemory(u32 size) {
        void* const pMem = MEMAllocFromAllocator(mspAllocator, size);
        NW4R_WARNING(pMem, 73, "can't alloc memory.");
        return pMem;
    }
    static void FreeMemory(void* pBlock) {
        MEMFreeToAllocator(mspAllocator, pBlock);
    }

    template <typename TObj> static TObj* NewObj();

    template <typename TObj, typename TParam1>
    static TObj* NewObj(TParam1 param1);

    template <typename TObj, typename TParam1, typename TParam2>
    static TObj* NewObj(TParam1 param1, TParam2 param2);

    template <typename TObj> static TObj* NewArray(u32 num);

    template <typename TObj> static void DeleteObj(TObj* pObj);

    template <typename TObj> static void DeleteArray(TObj objAry[], u32 num);

    template <typename TObj> static void DeletePrimArray(TObj objAray[]);

protected:
    static const u32 SIGNATURE_TEXTURELIST = FOURCC('t', 'x', 'l', '1');
    static const u32 SIGNATURE_FONTLIST = FOURCC('f', 'n', 'l', '1');
    static const u32 SIGNATURE_MATERIALLIST = FOURCC('m', 'a', 't', '1');
    static const u32 SIGNATURE_USERDATALIST = FOURCC('u', 's', 'd', '1');

    static const u32 SIGNATURE_ANIMATIONINFO = FOURCC('p', 'a', 'i', '1');

    static const u32 SIGNATURE_PANESTART = FOURCC('p', 'a', 's', '1');
    static const u32 SIGNATURE_PANEEND = FOURCC('p', 'a', 'e', '1');

    static const u32 SIGNATURE_GROUPSTART = FOURCC('g', 'r', 's', '1');
    static const u32 SIGNATURE_GROUPEND = FOURCC('g', 'r', 'e', '1');

protected:
    static Pane* BuildPaneObj(s32 kind, const void* pBinary,
                              const ResBlockSet& rBlockSet) DECOMP_DONT_INLINE;

protected:
    AnimTransformList mAnimTransList; // at 0x4
    Pane* mpRootPane;                 // at 0x10
    GroupContainer* mpGroupContainer; // at 0x14
    Size mLayoutSize;                 // at 0x18
    u8 mOriginType;                   // at 0x20

    static MEMAllocator* mspAllocator;
};

/******************************************************************************
 *
 * Utility functions
 *
 ******************************************************************************/

template <typename TObj> TObj* Layout::NewObj() {
    if (void* pMem = Layout::AllocMemory(sizeof(TObj))) {
        return new (pMem) TObj();
    }

    return NULL;
}

template <typename TObj, typename TParam1>
TObj* Layout::NewObj(TParam1 param1) {
    if (void* pMem = Layout::AllocMemory(sizeof(TObj))) {
        return new (pMem) TObj(param1);
    }

    return NULL;
}

template <typename TObj, typename TParam1, typename TParam2>
TObj* Layout::NewObj(TParam1 param1, TParam2 param2) {
    if (void* pMem = Layout::AllocMemory(sizeof(TObj))) {
        return new (pMem) TObj(param1, param2);
    }

    return NULL;
}

template <typename TObj> TObj* Layout::NewArray(u32 num) {
    void* pMem = AllocMemory(sizeof(TObj) * num);
    if (!pMem) {
        return NULL;
    }
    TObj* const objAry = static_cast<TObj*>(pMem);

    for (u32 i = 0; i < num; ++i) {
        new (&objAry[i]) TObj();
    }

    return objAry;
}

template <typename TObj> void Layout::DeleteObj(TObj* pObj) {
    if (pObj) {
        pObj->~TObj();
        FreeMemory(pObj);
    }
}

template <typename TObj> void Layout::DeleteArray(TObj objAry[], u32 num) {
    if (objAry) {
        for (u32 i = 0; i < num; ++i) {
            objAry[i].~TObj();
        }
        FreeMemory(objAry);
    }
}

template <typename TObj> void Layout::DeletePrimArray(TObj objAry[]) {
    if (objAry) {
        FreeMemory(objAry);
    }
}

} // namespace lyt
} // namespace nw4r

#endif
