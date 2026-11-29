#include <nw4r/g3d/res/resmdl.h>
#include <nw4r/g3d/scnroot.h>

namespace nw4r {
namespace g3d {

class ScnObjGatherEx : public ScnObjGather {
public:
    ScnObjGatherEx(ScnObj** bufOpa, ScnObj** bufXlu, u32 size)
        : ScnObjGather(bufOpa, bufXlu, size) {}

    virtual ~ScnObjGatherEx() {}

    //! @deprecated
    virtual void SetResMdl(ResMdl) {}
    //! @deprecated
    virtual ResMdl GetResMdl() const {
        return ResMdl(NULL);
    }

    virtual u32 TypeID() const = 0;

    bool HasEqualTarget(ScnObj* obj);

protected:
    virtual bool HasEqualTarget(ScnObjGatherEx* p) = 0;
};

/**
 * @~english @brief Class for batch rendering identical models within a group
 * scene.
 * @~japanese @brief グループシーン内の同一モデルを一括描画するためのクラス。
 */
class ScnGroupEx : public ScnGroup {
public:
    /**
     * @~english @brief Constructs a ScnGroupEx instance.
     * @~japanese @brief ScnGroupExインスタンスを構築する。
     *
     * @param pHeap
     * @param pSize
     * @param maxNumChildren
     * @param maxNumMdl
     * @param resMdl
     * @return ScnGroupEx*
     */
    static ScnGroupEx* Construct(MEMAllocator* pHeap, u32* pSize,
                                 u32 maxNumChildren, u32 maxNumMdl,
                                 ResMdl resMdl);

    virtual void G3dProc(u32 g3dproc, u32 param, void* pInfo);

protected:
    ScnObjGatherEx* GetGatherer() {
        return mpCollection;
    }

    ScnGroupEx(MEMAllocator* pHeap, ScnObj** pBuf, u32 maxNumChildren,
               ScnObjGatherEx* pCollection, bool bGatherOpa, bool bGatherXlu);

    virtual ~ScnGroupEx();

private:
    ScnObjGatherEx* mpCollection;

    NW4R_G3D_RTTI_DECL_DERIVED(ScnGroupEx, ScnGroup);

    friend class ScnObjGatherEx;
};

} // namespace g3d
} // namespace nw4r
