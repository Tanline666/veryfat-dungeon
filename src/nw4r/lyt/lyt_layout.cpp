#include <nw4r/lyt.h>
#include <nw4r/ut.h>

/******************************************************************************
 *
 * Utility functions
 *
 ******************************************************************************/
namespace {

using namespace nw4r;
using namespace nw4r::lyt;

} // namespace

namespace nw4r {
namespace lyt {

MEMAllocator* Layout::mspAllocator = NULL;

namespace {
void SetTagProcessorImpl(Pane* pPane, ut::WideTagProcessor* pProcessor) {
    TextBox* pTextBox = ut::DynamicCast<TextBox*>(pPane);
    if (pTextBox != NULL) {
        pTextBox->SetTagProcessor(pProcessor);
    }

    NW4R_UT_LINKLIST_FOREACH (it, pPane->GetChildList(),
                              { SetTagProcessorImpl(&*it, pProcessor); })
}

bool IsIncludeAnimationGroupRef(GroupContainer* pGroupContainer,
                                const AnimationGroupRef* const groupRefs,
                                u16 bindGroupNum, bool bDescendingBind,
                                Pane* pTargetPane) {
    for (u16 grpIdx = 0; grpIdx < bindGroupNum; ++grpIdx) {
        Group* const pGroup =
            pGroupContainer->FindGroupByName(groupRefs[grpIdx].GetName());
        detail::PaneLinkList& paneList = pGroup->GetPaneList();

        NW4R_UT_LINKLIST_FOREACH(it, paneList, if (it->mTarget == pTargetPane) {
            return TRUE;
        }

        if (bDescendingBind) {
            for (Pane* pParentPane = pTargetPane->GetParent(); pParentPane;
                     pParentPane = pParentPane->GetParent()) {
                if (it->mTarget == pParentPane) {
                    return TRUE;
                    }
                }
            }
        )
    }

    return FALSE;
}
} // namespace

/******************************************************************************
 *
 * Layout
 *
 ******************************************************************************/

Layout::Layout()
    : mpRootPane(NULL), mpGroupContainer(NULL), mLayoutSize(0.0f, 0.0f) {}

Layout::~Layout() {
    DeleteObj(mpGroupContainer);

    if (mpRootPane && !mpRootPane->IsUserAllocated()) {
        DeleteObj(mpRootPane);
    }

    NW4R_UT_LINKLIST_FOREACH_SAFE (it, mAnimTransList, {
        mAnimTransList.Erase(it);
        DeleteObj(&(*it));
    })
}

bool Layout::Build(const void* lytResBuf, ResourceAccessor* pAccessor) {
    const res::BinaryFileHeader* const pFileHead =
        static_cast<const res::BinaryFileHeader*>(lytResBuf);

    if (!detail::TestFileHeader(*pFileHead, SIGNATURE)) {
        NW4R_WARNING(FALSE, 168, "not layout file.");
        return FALSE;
    }

    if (!detail::TestFileVersion(*pFileHead)) {
        return FALSE;
    }

    ResBlockSet resBlockSet = {
        NULL,     // pTextureList
        NULL,     // pFontList
        NULL,     // pMaterialList
        pAccessor // pResAccessor
    };

    Pane* pParentPane = NULL;
    Pane* pLastPane = NULL;

    bool bReadRootGroup = false;
    int groupNestLevel = 0;

    const void* dataPtr =
        static_cast<const u8*>(lytResBuf) + pFileHead->headerSize;

    for (int i = 0; i < pFileHead->dataBlocks; i++) {
        const res::DataBlockHeader* pDataBlockHead =
            static_cast<const res::DataBlockHeader*>(dataPtr);

        switch (detail::GetSignatureInt(pDataBlockHead->kind)) {
        case res::Layout::SIGNATURE: {
            const res::Layout* pResLyt =
                static_cast<const res::Layout*>(dataPtr);
            mLayoutSize = pResLyt->layoutSize;
            break;
        }

        case SIGNATURE_TEXTURELIST: {
            resBlockSet.pTextureList =
                static_cast<const res::TextureList*>(dataPtr);
            break;
        }

        case SIGNATURE_FONTLIST: {
            resBlockSet.pFontList = static_cast<const res::FontList*>(dataPtr);
            break;
        }

        case SIGNATURE_MATERIALLIST: {
            resBlockSet.pMaterialList =
                static_cast<const res::MaterialList*>(dataPtr);
            break;
        }

        case res::Pane::SIGNATURE:
        case res::Picture::SIGNATURE:
        case res::TextBox::SIGNATURE:
        case res::Window::SIGNATURE:
        case res::Bounding::SIGNATURE: {
            Pane* pPane =
                BuildPaneObj(detail::GetSignatureInt(pDataBlockHead->kind),
                             dataPtr, resBlockSet);

            if (pPane != NULL) {
                if (mpRootPane == NULL) {
                    mpRootPane = pPane;
                }

                if (pParentPane != NULL) {
                    pParentPane->AppendChild(pPane);
                }

                pLastPane = pPane;
            }

            break;
        }

        case SIGNATURE_USERDATALIST:
            pLastPane->SetExtUserDataList(
                reinterpret_cast<const res::ExtUserDataList*>(pDataBlockHead));
            break;

        case SIGNATURE_PANESTART: {
            pParentPane = pLastPane;
            break;
        }

        case SIGNATURE_PANEEND: {
            pLastPane = pParentPane;
            pParentPane = pLastPane->GetParent();
            break;
        }

        case res::Group::SIGNATURE: {
            if (!bReadRootGroup) {
                bReadRootGroup = TRUE;
                mpGroupContainer = NewObj<GroupContainer>();
                break;
            }

            if (mpGroupContainer != NULL && groupNestLevel == 1) {
                Group* pGroup = NewObj<Group>(
                    reinterpret_cast<const res::Group*>(pDataBlockHead),
                    mpRootPane);

                if (pGroup != NULL) {
                    mpGroupContainer->AppendGroup(pGroup);
                }
            }

            break;
        }

        case SIGNATURE_GROUPSTART: {
            groupNestLevel++;
            break;
        }

        case SIGNATURE_GROUPEND: {
            groupNestLevel--;
            break;
        }
        }

        dataPtr = static_cast<const u8*>(dataPtr) + pDataBlockHead->size;
    }

    return TRUE;
}

AnimTransform* Layout::CreateAnimTransform() {
    NW4R_NULL_ASSERT(mspAllocator, 285);

    AnimTransformBasic* const pAnimTrans = NewObj<AnimTransformBasic>();
    if (pAnimTrans) {
        mAnimTransList.PushBack(pAnimTrans);
    }
    return pAnimTrans;
}

AnimTransform* Layout::CreateAnimTransform(const void* animResBuf,
                                           ResourceAccessor* pResAcsr) {
    return CreateAnimTransform(AnimResource(animResBuf), pResAcsr);
}

AnimTransform* Layout::CreateAnimTransform(const AnimResource& animRes,
                                           ResourceAccessor* pResAcsr) {
    const res::AnimationBlock* const pAnimBlock = animRes.GetResourceBlock();
    if (!pAnimBlock) {
        return 0;
    }

    AnimTransform* const pAnimTrans = CreateAnimTransform();
    if (pAnimTrans) {
        pAnimTrans->SetResource(pAnimBlock, pResAcsr);
    }

    return pAnimTrans;
}

void Layout::BindAnimation(AnimTransform* pAnimTrans) {
    if (mpRootPane == NULL) {
        return;
    }

    mpRootPane->BindAnimation(pAnimTrans, TRUE);
}

void Layout::UnbindAnimation(AnimTransform* pAnimTrans) {
    if (mpRootPane == NULL) {
        return;
    }

    mpRootPane->UnbindAnimation(pAnimTrans, TRUE);
}

void Layout::UnbindAllAnimation() {
    UnbindAnimation(NULL);
}

bool Layout::BindAnimationAuto(const AnimResource& animRes,
                               ResourceAccessor* pResAcsr) {
    if (!mpRootPane) {
        return FALSE;
    }
    if (!animRes.GetResourceBlock()) {
        return FALSE;
    }

    AnimTransform* const pAnimTrans = CreateAnimTransform();
    NW4R_NULL_ASSERT(pAnimTrans, 366);

    const u16 bindGroupNum = animRes.GetGroupNum();
    u16 animNum = 0;
    if (bindGroupNum == 0) {

        animNum = animRes.GetResourceBlock()->animContNum;
        pAnimTrans->SetResource(animRes.GetResourceBlock(), pResAcsr, animNum);
        mpRootPane->BindAnimation(pAnimTrans, TRUE, TRUE);
    } else {

        const AnimationGroupRef* const groupRefs = animRes.GetGroupArray();

        for (int grpIdx = 0; grpIdx < bindGroupNum; ++grpIdx) {
            Group* const pGroup =
                mpGroupContainer->FindGroupByName(groupRefs[grpIdx].GetName());

            NW4R_NULL_ASSERT(pGroup, 389);
            animNum +=
                animRes.CalcAnimationNum(pGroup, animRes.IsDescendingBind());
        }

        pAnimTrans->SetResource(animRes.GetResourceBlock(), pResAcsr, animNum);
        for (int grpIdx = 0; grpIdx < bindGroupNum; ++grpIdx) {
            Group* const pGroup =
                mpGroupContainer->FindGroupByName(groupRefs[grpIdx].GetName());

            lyt::BindAnimation(pGroup, pAnimTrans, animRes.IsDescendingBind(),
                               TRUE);
        }
    }

    const u16 animShareInfoNum = animRes.GetAnimationShareInfoNum();
    if (animShareInfoNum > 0) {
        const AnimationShareInfo* const animShareInfoAry =
            animRes.GetAnimationShareInfoArray();
        NW4R_NULL_ASSERT(animShareInfoAry, 411);

        for (int i = 0; i < animShareInfoNum; ++i) {

            Pane* const pSrcPane = mpRootPane->FindPaneByName(
                animShareInfoAry[i].GetSrcPaneName());

            NW4R_NULL_ASSERT(pSrcPane, 416);
            detail::AnimPaneTree animPaneTree(pSrcPane, animRes);
            if (!animPaneTree.IsEnabled()) {
                continue;
            }

            Group* const pGroup = GetGroupContainer()->FindGroupByName(
                animShareInfoAry[i].GetTargetGroupName());
            NW4R_NULL_ASSERT(pGroup, 424);

            detail::PaneLinkList& paneList = pGroup->GetPaneList();
            u32 animIdx = 0;

            NW4R_UT_LINKLIST_FOREACH(it, paneList, ++animIdx; if (it->mTarget != pSrcPane) {
                if (bindGroupNum > 0) {
                    const bool bInclude = IsIncludeAnimationGroupRef(mpGroupContainer, 
                        animRes.GetGroupArray(), bindGroupNum, 
                        animRes.IsDescendingBind(), it->mTarget);

                    if (!bInclude) {
                        continue;
                    }
                }

                animPaneTree.Bind(this, it->mTarget, pResAcsr);
            });
        }
    }

    return TRUE;
}

void Layout::SetAnimationEnable(AnimTransform* pAnimTrans, bool enable) {
    if (mpRootPane == NULL) {
        return;
    }

    mpRootPane->SetAnimationEnable(pAnimTrans, enable, true);
}

void Layout::CalculateMtx(const DrawInfo& rInfo) {
    if (mpRootPane == NULL) {
        return;
    }

    mpRootPane->CalculateMtx(rInfo);
}

void Layout::Draw(const DrawInfo& rInfo) {
    if (mpRootPane == NULL) {
        return;
    }

    mpRootPane->Draw(rInfo);
}

void Layout::Animate(u32 option) {
    if (mpRootPane == NULL) {
        return;
    }

    mpRootPane->Animate(option);
}

const ut::Rect Layout::GetLayoutRect() const {
    return ut::Rect(-mLayoutSize.width / 2, mLayoutSize.height / 2,
                    mLayoutSize.width / 2, -mLayoutSize.height / 2);
}

void Layout::SetTagProcessor(ut::WideTagProcessor* pProcessor) {
    SetTagProcessorImpl(mpRootPane, pProcessor);
}

Pane* Layout::BuildPaneObj(s32 kind, const void* pBinary,
                           const ResBlockSet& rBlockSet) {

    switch (kind) {
    case res::Pane::SIGNATURE: {
        const res::Pane* pRes = static_cast<const res::Pane*>(pBinary);
        return NewObj<Pane>(pRes);
    }

    case res::Picture::SIGNATURE: {
        const res::Picture* pRes = static_cast<const res::Picture*>(pBinary);
        return NewObj<Picture>(pRes, rBlockSet);
    }

    case res::TextBox::SIGNATURE: {
        const res::TextBox* pRes = static_cast<const res::TextBox*>(pBinary);
        return NewObj<TextBox>(pRes, rBlockSet);
    }

    case res::Window::SIGNATURE: {
        const res::Window* pRes = static_cast<const res::Window*>(pBinary);
        return NewObj<Window>(pRes, rBlockSet);
    }

    case res::Bounding::SIGNATURE: {
        const res::Bounding* pRes = static_cast<const res::Bounding*>(pBinary);
        return NewObj<Bounding>(pRes, rBlockSet);
    }

    default: {
        return NULL;
    }
    }
}

} // namespace lyt
} // namespace nw4r
