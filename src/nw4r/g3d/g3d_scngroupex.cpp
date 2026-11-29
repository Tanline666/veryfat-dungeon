#include <nw4r/g3d.h>

namespace nw4r {
namespace g3d {

bool ScnObjGatherEx::HasEqualTarget(ScnObj* obj) {
    ScnGroupEx* pGrp = G3dObj::DynamicCast<ScnGroupEx>(obj);
    return (pGrp != NULL && HasEqualTarget(pGrp->GetGatherer()));
}

//! Class needs to be defined in cpp due to assertion info.
/**
 * @~english @brief Class for dividing a ScnObj instance between two
 * IScnObjGather instances.
 * @~japanese @brief
 * 2つのIScnObjGatherインスタンスに1つのScnObjインスタンスを分配する。
 */
class ScnObjGatherDiv : public IScnObjGather {
public:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     *
     * @param pRoot
     * @param pGrpEx
     */
    ScnObjGatherDiv(IScnObjGather* pRoot, ScnObjGatherEx* pGrpEx)
        : mpRoot(pRoot), mpGrpEx(pGrpEx) {
        NW4R_NULL_ASSERT(pRoot, 67);
        NW4R_NULL_ASSERT(pGrpEx, 68);
    }
    /**
     * @~english @brief Destructor
     * @~japanese @brief デストラクタ
     */
    virtual ~ScnObjGatherDiv() {}

    virtual CullingStatus Add(ScnObj* obj, bool bAddToOpa, bool bAddToXlu);

    virtual void Clear() {
        NW4R_ASSERT(0, 78);
    }
    virtual void ZSort() {
        NW4R_ASSERT(0, 80);
    }
    virtual void Sort() {
        NW4R_ASSERT(0, 82);
    }
    virtual void Sort(LessThanFunc, LessThanFunc) {
        NW4R_ASSERT(0, 85);
    }
    virtual void DrawOpa(ResMdlDrawMode*) {
        NW4R_ASSERT(0, 88);
    }
    virtual void DrawXlu(ResMdlDrawMode*) {
        NW4R_ASSERT(0, 91);
    }
    virtual CheckStatus CheckScnObj(ScnObj*);

private:
    IScnObjGather* mpRoot;
    ScnObjGatherEx* mpGrpEx;
};

IScnObjGather::CheckStatus ScnObjGatherDiv::CheckScnObj(ScnObj*) {
    return IScnObjGather::CHECKSTATUS_GATHER_SCNOBJ;
}

IScnObjGather::CullingStatus ScnObjGatherDiv::Add(ScnObj* obj, bool bAddToOpa,
                                                  bool bAddToXlu) {
    IScnObjGather::CheckStatus status;
    status = mpGrpEx->CheckScnObj(obj);

    if (status == CHECKSTATUS_GATHER_SCNOBJ) {
        return mpGrpEx->Add(obj, bAddToOpa, bAddToXlu);
    }

    if (mpGrpEx->HasEqualTarget(obj)) {
        return CULLINGSTATUS_NOTEST;
    }

    return mpRoot->Add(obj, bAddToOpa, bAddToXlu);
}

class ScnObjGatherExScnMdl : public ScnObjGatherEx {
public:
    ScnObjGatherExScnMdl(ScnObj** bufOpa, ScnObj** bufXlu, u32 size,
                         ResMdl mdl);
    /**
     * @~english @brief Destructor
     * @~japanese @brief デストラクタ
     */
    virtual ~ScnObjGatherExScnMdl() {}

    virtual void DrawOpa(ResMdlDrawMode* pForceDrawMode);
    virtual void DrawXlu(ResMdlDrawMode* pForceDrawMode);

    virtual CheckStatus CheckScnObj(ScnObj* obj);

    virtual void SetResMdl(ResMdl mdl) {
        if (mdl != mMdl) {
            mpByteCodeOpa =
                mdl.IsValid() ? mdl.GetResByteCode("DrawOpa") : NULL;
            mpByteCodeXlu =
                mdl.IsValid() ? mdl.GetResByteCode("DrawXlu") : NULL;
            mMdl = mdl;
            Clear();
        }
    }

    virtual u32 TypeID() const {
        return 'SGEX';
    }

    virtual ResMdl GetResMdl() const {
        return mMdl;
    }

protected:
    virtual bool HasEqualTarget(ScnObjGatherEx* p);

private:
    void DrawLoop(const u8* pByteCode, u32 numScnObj, ScnObj** scnObjArray,
                  ResMdlDrawMode* pForceDrawMode, bool bOpacity);

private:
    ResMdl mMdl;
    const u8* mpByteCodeOpa;
    const u8* mpByteCodeXlu;
};

void ScnObjGatherExScnMdl::DrawOpa(ResMdlDrawMode* pForceDrawMode) {
    if (mpByteCodeOpa) {
        DrawLoop(mpByteCodeOpa, mNumScnObjOpa, mpArrayOpa, pForceDrawMode,
                 TRUE);
    }
}

void ScnObjGatherExScnMdl::DrawXlu(ResMdlDrawMode* pForceDrawMode) {
    if (mpByteCodeXlu) {
        DrawLoop(mpByteCodeXlu, mNumScnObjXlu, mpArrayXlu, pForceDrawMode,
                 false);
    }
}

IScnObjGather::CheckStatus ScnObjGatherExScnMdl::CheckScnObj(ScnObj* obj) {
    ScnMdlSimple* pMdlSmpl = G3dObj::DynamicCast<ScnMdlSimple>(obj);

    if (pMdlSmpl && pMdlSmpl->GetResMdl() == GetResMdl() &&
        !pMdlSmpl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_MATCLR) &&
        !pMdlSmpl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_TEXPAT) &&
        !pMdlSmpl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_TEXSRT) &&
        !pMdlSmpl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_SHP)) {

        NW4R_ASSERT(pMdlSmpl->GetResMdl().IsValid(), 207);
        return IScnObjGather::CHECKSTATUS_GATHER_SCNOBJ;

    } else {
        return IScnObjGather::CHECKSTATUS_IGNORE_SCNOBJ;
    }
}

void ScnObjGatherExScnMdl::DrawLoop(const u8* pByteCode, u32 numScnObj,
                                    ScnObj** scnObjArray,
                                    ResMdlDrawMode* pForceDrawMode,
                                    bool bOpacity) {
    ResNode node;
    ResMat mat, prevMat;
    ResShp shp;
    u8 c;

    NW4R_ASSERT(GetResMdl().IsValid(), 228);

    bool bIgnoreMaterial =
        pForceDrawMode && (*pForceDrawMode & RESMDL_DRAWMODE_IGNORE_MATERIAL);

    while ((c = *pByteCode) != ResByteCodeData::END) {
        NW4R_ASSERT(c == ResByteCodeData::DRAW, 234);

        mat = GetResMdl().GetResMat((pByteCode[1] << 8) | pByteCode[2]);
        shp = GetResMdl().GetResShp((pByteCode[3] << 8) | pByteCode[4]);
        node = GetResMdl().GetResNode((pByteCode[5] << 8) | pByteCode[6]);

        bool bFirst = TRUE;

        for (u32 i = 0; i < numScnObj; ++i) {
            u32 optID = bOpacity ? ScnObj::OPTID_DISABLE_DRAW_OPA
                                 : ScnObj::OPTID_DISABLE_DRAW_XLU;
            u32 tmp;
            scnObjArray[i]->GetScnObjOption(optID, &tmp);
            if (tmp) {
                continue;
            }

            u32 ctrl = DRAW1MAT1SHP_CTRL_NOPPCSYNC;
            if (pForceDrawMode &&
                (*pForceDrawMode & RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
            }

            ScnMdl* pScnMdl = G3dObj::DynamicCast<ScnMdl>(scnObjArray[i]);
            if (pScnMdl) {
                if (ScnMdl::CopiedVisAccess(pScnMdl, node.GetID())
                        .IsVisible()) {
                    G3DState::SetViewPosNrmMtxArray(
                        pScnMdl->GetViewPosMtxArray(),
                        pScnMdl->GetViewNrmMtxArray(),
                        pScnMdl->GetViewTexMtxArray());

                    if (!pForceDrawMode && (pScnMdl->GetDrawMode() &
                                            RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                        ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
                    }

                    Draw1Mat1ShpDirectly(
                        (bIgnoreMaterial || !bFirst || mat == prevMat)
                            ? ResMat(NULL)
                            : mat,
                        shp, NULL, NULL, ctrl, NULL,
                        detail::GetIndMtxOp(mat, node, shp));
                }
            } else {
                if (node.IsVisible()) {
                    ScnMdlSimple* pScnMdlSimple;
                    pScnMdlSimple =
                        G3dObj::DynamicCast<ScnMdlSimple>(scnObjArray[i]);
                    NW4R_NULL_ASSERT(pScnMdlSimple, 284);

                    G3DState::SetViewPosNrmMtxArray(
                        pScnMdlSimple->GetViewPosMtxArray(),
                        pScnMdlSimple->GetViewNrmMtxArray(),
                        pScnMdlSimple->GetViewTexMtxArray());

                    if (!pForceDrawMode && (pScnMdlSimple->GetDrawMode() &
                                            RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                        ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
                    }

                    Draw1Mat1ShpDirectly(
                        (bIgnoreMaterial || !bFirst || mat == prevMat)
                            ? ResMat(NULL)
                            : mat,
                        shp, NULL, NULL, ctrl, NULL,
                        detail::GetIndMtxOp(mat, node, shp));
                }
            }

            bFirst = FALSE;
        }

        prevMat = mat;
        pByteCode += 8;
    }
}

bool ScnObjGatherExScnMdl::HasEqualTarget(ScnObjGatherEx* p) {
    if (TypeID() == p->TypeID()) {
        ScnObjGatherExScnMdl* pp = reinterpret_cast<ScnObjGatherExScnMdl*>(p);
        if (pp->mMdl == mMdl) {
            return TRUE;
        }
    }

    return FALSE;
}

ScnObjGatherExScnMdl::ScnObjGatherExScnMdl(ScnObj** bufOpa, ScnObj** bufXlu,
                                           u32 size, ResMdl mdl)
    : ScnObjGatherEx(bufOpa, bufXlu, size),
      mMdl(mdl),
      mpByteCodeOpa(mdl.IsValid() ? mdl.GetResByteCode("DrawOpa") : NULL),
      mpByteCodeXlu(mdl.IsValid() ? mdl.GetResByteCode("DrawXlu") : NULL) {}

NW4R_G3D_RTTI_DEF(ScnGroupEx);

ScnGroupEx* ScnGroupEx::Construct(MEMAllocator* pHeap, u32* pSize,
                                  u32 maxNumChildren, u32 maxNumMdl,
                                  ResMdl resMdl) {
    ScnGroupEx* pObj = NULL;

    u32 sizeScnGroupEx = sizeof(ScnGroupEx);
    u32 sizeCldArray = sizeof(ScnObj*) * maxNumChildren;
    u32 sizeBufScnObj =
        sizeof(ScnObj*) * maxNumMdl + sizeof(ScnObj*) * maxNumMdl;
    u32 sizeScnObjGatherExScnMdl = sizeof(ScnObjGatherExScnMdl);

    u32 ofsCldArray = align4(sizeScnGroupEx);
    u32 ofsBufScnObj = align4(ofsCldArray + sizeCldArray);
    u32 ofsScnObjGatherExScnMdl = align4(ofsBufScnObj + sizeBufScnObj);

    u32 size = align4(ofsScnObjGatherExScnMdl + sizeScnObjGatherExScnMdl);

    if (pSize != NULL) {
        NW4R_POINTER_ASSERT(pSize, 476);
        *pSize = size;
    }

    if (pHeap) {
        u8* buf = reinterpret_cast<u8*>(Alloc(pHeap, size));

        if (!buf) {
            return NULL;
        }

        ScnObj** pBufScnObj = reinterpret_cast<ScnObj**>(buf + ofsBufScnObj);

        ScnObjGatherExScnMdl* pScnObjGather =
            new (buf + ofsScnObjGatherExScnMdl) ScnObjGatherExScnMdl(
                pBufScnObj, pBufScnObj + maxNumMdl, maxNumMdl, resMdl);

        pObj = new (buf)
            ScnGroupEx(pHeap, reinterpret_cast<ScnObj**>(buf + ofsCldArray),
                       maxNumChildren, pScnObjGather, TRUE, TRUE);
    }

    return pObj;
}

void ScnGroupEx::G3dProc(u32 g3dproc, u32 param, void* pInfo) {
    if (IsG3dProcDisabled(g3dproc)) {
        return;
    }

    switch (g3dproc) {
    case G3DPROC_GATHER_SCNOBJ: {
        IScnObjGather* p = reinterpret_cast<IScnObjGather*>(pInfo);
        p->Add(this, bool(!TestScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA)),
               bool(!TestScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU)));

        GetGatherer()->Clear();
        ScnObjGatherDiv div(p, GetGatherer());

        for (u32 i = 0; i < Size(); ++i) {
            (*this)[i]->G3dProc(g3dproc, param, &div);
        }
    } break;
    case G3DPROC_ZSORT: {
        switch (param) {
        case 0:
            GetGatherer()->ZSort();
            break;
        case 1:
            GetGatherer()->Sort();
            break;
        case 2: {
            IScnObjGather::LessThanFunc* func =
                (IScnObjGather::LessThanFunc*)((void**)pInfo)[1];
            GetGatherer()->Sort(func[0], func[1]);
        } break;
        default:
            NW4R_ASSERT(0, 626);
            break;
        }
        DefG3dProcScnGroup(g3dproc, param, pInfo);
    } break;
    case G3DPROC_DRAW_OPA:
        CheckCallback_DRAW_OPA(CALLBACK_TIMING_A, param, pInfo);

        GetGatherer()->DrawOpa((ResMdlDrawMode*)pInfo);

        CheckCallback_DRAW_OPA(CALLBACK_TIMING_C, param, pInfo);
        break;
    case G3DPROC_DRAW_XLU:
        CheckCallback_DRAW_XLU(CALLBACK_TIMING_A, param, pInfo);

        GetGatherer()->DrawXlu((ResMdlDrawMode*)pInfo);

        CheckCallback_DRAW_XLU(CALLBACK_TIMING_C, param, pInfo);
        break;
    default:
        DefG3dProcScnGroup(g3dproc, param, pInfo);
        break;
    }
}

ScnGroupEx::ScnGroupEx(MEMAllocator* pHeap, ScnObj** pBuf, u32 maxNumChildren,
                       ScnObjGatherEx* pCollection, bool bGatherOpa,
                       bool bGatherXlu)
    : ScnGroup(pHeap, pBuf, maxNumChildren), mpCollection(pCollection) {
    // Target of Gather.
    SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA, !bGatherOpa);
    SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU, !bGatherXlu);
}

ScnGroupEx::~ScnGroupEx() {}

} // namespace g3d
} // namespace nw4r
