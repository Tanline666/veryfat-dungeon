#ifndef NW4R_LYT_PANE_H
#define NW4R_LYT_PANE_H
#include <nw4r/types_nw4r.h>

#include <nw4r/lyt/animation.h>
#include <nw4r/lyt/common.h>
#include <nw4r/lyt/resources.h>
#include <nw4r/lyt/types.h>
#include <nw4r/math.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace lyt {

// Forward declarations
class DrawInfo;
class Material;

/******************************************************************************
 *
 * AnimOption
 *
 ******************************************************************************/
enum AnimOption {
    ANIMOPTION_SKIP_INVISIBLE = (1 << 0),
};

namespace detail {

/******************************************************************************
 *
 * PaneBase
 *
 ******************************************************************************/
class PaneBase {
public:
    PaneBase();
    virtual ~PaneBase(); // at 0x8

public:
    NW4R_UT_LINKLIST_NODE_DECL(); // at 0x4
};

} // namespace detail

namespace res {

/******************************************************************************
 *
 * PAN1 binary layout
 *
 ******************************************************************************/
struct Pane {
    static const u32 SIGNATURE = FOURCC('p', 'a', 'n', '1');

    DataBlockHeader blockHeader;               // at 0x0
    u8 flag;                                   // at 0x8
    u8 basePosition;                           // at 0x9
    u8 alpha;                                  // at 0xA
    u8 padding;                                // at 0xB
    char name[NW4R_LYT_RES_NAME_LEN];          // at 0xC
    char userData[NW4R_LYT_PANE_USERDATA_LEN]; // at 0x1C
    math::VEC3 translate;                      // at 0x24
    math::VEC3 rotate;                         // at 0x30
    math::VEC2 scale;                          // at 0x3C
    Size size;                                 // at 0x44
};

} // namespace res

/**
 * @~english @brief Base class for panes.
 * @~japanese @brief ペインの基底クラス。
 */
class Pane : public detail::PaneBase {
public:
    NW4R_UT_RTTI_DECL(Pane);

private:
    enum {
        BIT_VISIBLE,
        BIT_INFLUENCED_ALPHA,
        BIT_LOCATION_ADJUST,
    };

    // Need the typedef before the class definition is complete
    typedef ut::LinkList<Pane, offsetof(PaneBase, node)> PaneList;

public:
    Pane();
    Pane(const res::Pane* pRes);
    /**
     * @~english @brief Destructor
     * @~japanese @brief デストラクタ
     */
    virtual ~Pane(); // at 0x8

    /**
     * @~english @brief Calculates the rendering matrix.
     * @~japanese @brief 描画行列を計算する。
     *
     * @~english @param drawInfo Reference to rendering information
     * @~japanese @param drawInfo 描画情報への参照
     */
    virtual void CalculateMtx(const DrawInfo& drawInfo); // at 0x10
    void CalculateMtxChild(const DrawInfo& drawInfo);

    /**
     * @~english @brief Renders all panes (including child panes).
     * @~japanese @brief 子ペインを含む、全てのペインを描画する。
     * @~english @note As this function performs the rendering itself through
     * DrawSelf(), it does nothing in the product version.
     * @~japanese @note この関数は DrawSelf()
     * で描画を行うから、製品版では何をしてない。
     *
     * @~english @param drawInfo Reference to rendering information
     * @~japanese @param drawInfo 描画情報への参照
     */
    virtual void Draw(const DrawInfo& drawInfo); // at 0x14
    /**
     * @~english @brief Performs the self-rendering process.
     * @~japanese @brief 自身の描画処理を行う。
     * @~english @note Does nothing in the product version.
     * @~japanese @note 製品版では何をしてない。
     *
     * @~english @param drawInfo Reference to rendering information
     * @~japanese @param drawInfo 描画情報への参照
     */
    virtual void DrawSelf(const DrawInfo& drawInfo); // at 0x18

    /**
     * @~english @brief Calculates animation results for the pane and its
     * children.
     * @~japanese @brief ペインと子ペインとのアニメ結果を計算する。
     *
     * @~english @param option If set to ANIMOPTION_SKIP_INVISIBLE, excludes
     * hidden panes from the calculation
     * @~japanese @param option
     * ANIMOPTION_SKIP_INVISIBLEに設定したら非表示のペインを計算から除く
     */
    virtual void Animate(u32 option = 0); // at 0x1C
    /**
     * @~english @brief Calculates animation results for the pane itself.
     * @~japanese @brief ペイン自身のアニメ結果を計算する。
     *
     * @~english @param option If set to ANIMOPTION_SKIP_INVISIBLE, excludes
     * hidden panes from the calculation
     * @~japanese @param option
     * ANIMOPTION_SKIP_INVISIBLEに設定したら非表示のペインを計算から除く
     */
    virtual void AnimateSelf(u32 option = 0); // at 0x20

    virtual ut::Color GetVtxColor(u32 idx) const;       // at 0x24
    virtual void SetVtxColor(u32 idx, ut::Color color); // at 0x28
    virtual u8 GetColorElement(u32 idx) const;          // at 0x2C
    virtual void SetColorElement(u32 idx, u8 value);    // at 0x30
    virtual u8 GetVtxColorElement(u32 idx) const;       // at 0x34
    virtual void SetVtxColorElement(u32 idx, u8 value); // at 0x38

    /**
     * @~english @brief Searches for panes with the specified name.
     * @~japanese @brief 指定した名前を持つペインを検索する。
     *
     * @~english @param findName Pane name to search for
     * @~japanese @param findName 検索するペイン名
     * @~english @param bRecursive Whether to also search child panes
     * @~japanese @param bRecursive 子ペインも検索するかどうか
     * @~english @return A pointer to a pane with the given name if it
     * exists, otherwise NULL
     * @~japanese @return 指定した名前を持つペインが存在したらそのペイン
     * へのポインタ、さもなければNULL
     */
    virtual Pane* FindPaneByName(const char* pName,
                                 bool recursive = TRUE); // at 0x3C
    /**
     * @~english @brief Searches for materials with the specified name.
     * @~japanese @brief 指定した名前を持つマテリアルを検索する。
     *
     * @~english @param findName Material name to search for
     * @~japanese @param findName 検索するマテリアル名
     * @~english @param bRecursive Whether to also search child panes
     * @~japanese @param bRecursive 子ペインも検索するかどうか
     * @~english @return A pointer to a material with the given name if it
     * exists, otherwise NULL
     * @~japanese @return 指定した名前を持つマテリアルが存在したらそのマテリアル
     * へのポインタ、さもなければNULL
     */
    virtual Material* FindMaterialByName(const char* findName,
                                         bool bRecursive); // at 0x40

    /**
     * @~english @brief Binds a given animation to the pane.
     * @~japanese @brief 指定したアニメーションをペインに関連付ける。
     *
     * @~english @param pAnimTrans Pointer to animation
     * @~japanese @param pAnimTrans アニメーションへのポインタ
     * @~english @param bRecursive If set to TRUE, binds child panes too
     * (default is TRUE)
     * @~japanese @param bRecursive TRUEに設定したら子ペインも関連付ける
     *（デフォルトはTRUE）
     * @~english @param bDisable If set to TRUE, disables bound animations
     * @~japanese @param bDisable TRUEに設定したら関連付けたアニメを無効化
     * （デフォルトはFALSE）
     */
    virtual void BindAnimation(AnimTransform* pAnimTrans,
                               bool bRecursive = TRUE,
                               bool bDisable = FALSE); // at 0x44
    virtual void UnbindAnimation(AnimTransform* pAnimTrans,
                                 bool bRecursive); // at 0x48

    virtual void UnbindAllAnimation(bool recursive);             // at 0x4C
    virtual void UnbindAnimationSelf(AnimTransform* pAnimTrans); // at 0x50

    virtual AnimationLink*
    FindAnimationLinkSelf(AnimTransform* pAnimTrans); // at 0x54
    virtual AnimationLink*
    FindAnimationLinkSelf(const AnimResource& rRes); // at 0x58

    virtual void SetAnimationEnable(AnimTransform* pAnimTrans, bool enable,
                                    bool recursive = TRUE); // at 0x5C
    virtual void SetAnimationEnable(const AnimResource& rRes, bool enable,
                                    bool recursive = TRUE); // at 0x60

    virtual u8 GetMaterialNum() const; // at 0x64

    virtual Material* GetMaterial() const; // at 0x68

    virtual Material* GetMaterial(u32 idx) const; // at 0x6C

    void AppendChild(Pane* pChild);
    void RemoveChild(Pane* pChild);

    const ut::Rect GetPaneRect() const;
    /**
     * @~english @deprecated Gets the pane's local coordinate rectangle.
     * Superseded by the no-variable version.
     * @~japanese @deprecated ペインのローカル座標軸での矩形を取得する。
     * 引数なし版に取って代わられた。
     *
     * @~english @param rInfo Dummy variable
     * @~japanese @param rInfo ダミー引数
     */
    const ut::Rect GetPaneRect(const DrawInfo& rInfo) const;

    void AddAnimationLink(AnimationLink* pAnimLink);

    const math::VEC2 GetVtxPos() const;

    Pane* GetParent() const {
        return mpParent;
    }

    PaneList& GetChildList() {
        return mChildList;
    }

    void SetSRTElement(u32 idx, f32 value) {
        reinterpret_cast<f32*>(&mTranslate)[idx] = value;
    }

    const math::VEC3& GetTranslate() const {
        return mTranslate;
    }
    void SetTranslate(const math::VEC2& rTransXY) {
        SetTranslate(math::VEC3(rTransXY.x, rTransXY.y, 0.0f));
    }
    void SetTranslate(const math::VEC3& rTrans) {
        mTranslate = rTrans;
    }

    const math::VEC3& GetRotate() const {
        return mRotate;
    }
    void SetRotate(const math::VEC3& rRotate) {
        mRotate = rRotate;
    }

    const math::VEC2& GetScale() const {
        return mScale;
    }
    void SetScale(const math::VEC2& rScale) {
        mScale = rScale;
    }

    const Size& GetSize() const {
        return mSize;
    }
    void SetSize(const Size& rSize) {
        mSize = rSize;
    }

    const math::MTX34& GetMtx() const {
        return mMtx;
    }
    void SetMtx(const math::MTX34& rMtx) {
        mMtx = rMtx;
    }

    const math::MTX34& GetGlobalMtx() const {
        return mGlbMtx;
    }
    void SetGlobalMtx(const math::MTX34& rGlbMtx) {
        mGlbMtx = rGlbMtx;
    }

    u8 GetAlpha() const {
        return mAlpha;
    }
    void SetAlpha(u8 alpha) {
        mAlpha = alpha;
    }

    u8 GetGlbAlpha() const {
        return mGlbAlpha;
    }
    void SetGlbAlpha(u8 alpha) {
        mGlbAlpha = alpha;
    }

    u8 GetBasePositionH() const {
        return detail::GetHorizontalPosition(mBasePosition);
    }
    void SetBasePositionH(u8 position) {
        detail::SetHorizontalPosition(&mBasePosition, position);
    }

    u8 GetBasePositionV() const {
        return detail::GetVerticalPosition(mBasePosition);
    }
    void SetBasePositionV(u8 position) {
        detail::SetVerticalPosition(&mBasePosition, position);
    }

    /**
     * @~english @brief Checks if a pane is visible or not.
     * @~japanese @brief ペインが表示されるかどうかを調べる。
     *
     * @~english @return TRUE if displayed
     * @~japanese @return 表示されるならTRUE
     */
    bool IsVisible() const {
        return detail::TestBit(mFlag, BIT_VISIBLE);
    }
    void SetVisible(bool visible) {
        detail::SetBit(&mFlag, BIT_VISIBLE, visible);
    }

    bool IsInfluencedAlpha() const {
        return detail::TestBit(mFlag, BIT_INFLUENCED_ALPHA);
    }
    void SetInfluencedAlpha(bool influenced) {
        detail::SetBit(&mFlag, BIT_INFLUENCED_ALPHA, influenced);
    }

    /**
     * @~english @brief Checks whether location adjustment is performed for the
     * pane.
     * @~japanese @brief ペインの位置調整が行うかどうかを調べる。
     *
     * @~english @return TRUE if location adjustment is performed
     * @~japanese @return 位置調整が行ったらTRUE
     */
    bool IsLocationAdjust() const {
        return detail::TestBit(mFlag, BIT_LOCATION_ADJUST);
    }
    void SetLocationAdjust(bool adjust) {
        detail::SetBit(&mFlag, BIT_LOCATION_ADJUST, adjust);
    }

    const char* GetName() const {
        return mName;
    }
    void SetName(const char* pName);

    const char* GetUserData() const {
        return mUserData;
    }
    void SetUserData(const char* pUserData);

    void SetExtUserDataList(const res::ExtUserDataList* pBlock) {
        mpExtUserDataList = pBlock;
    }

    bool IsUserAllocated() const {
        return mbUserAllocated;
    }

protected:
    Pane* mpParent;              // at 0xC
    PaneList mChildList;         // at 0x10
    AnimationLinkList mAnimList; // at 0x1C
    Material* mpMaterial;        // at 0x28

    math::VEC3 mTranslate; // at 0x2C
    math::VEC3 mRotate;    // at 0x38
    math::VEC2 mScale;     // at 0x44
    Size mSize;            // at 0x4C

    math::MTX34 mMtx;    // at 0x54
    math::MTX34 mGlbMtx; // at 0x84

    const res::ExtUserDataList* mpExtUserDataList; // at 0xB4

    u8 mAlpha;        // at 0xB8
    u8 mGlbAlpha;     // at 0xB9
    u8 mBasePosition; // at 0xBA
    u8 mFlag;         // at 0xBB

    char mName[NW4R_LYT_RES_NAME_LEN + 1];          // at 0xBC
    char mUserData[NW4R_LYT_PANE_USERDATA_LEN + 1]; // at 0xCD

    bool mbUserAllocated; // at 0xD6
    u8 PADDING_0xD7;      // at 0xD7

protected:
    virtual void LoadMtx(const DrawInfo& rInfo); // at 0x70
    void InsertChild(PaneList::Iterator next, Pane* pChild);

private:
    void Init();
};

NW4R_UT_LINKLIST_TYPEDEF_DECL(Pane);

} // namespace lyt
} // namespace nw4r

#endif
