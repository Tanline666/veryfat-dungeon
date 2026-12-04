#ifndef NW4R_SND_SOUND_3D_LISTENER_H
#define NW4R_SND_SOUND_3D_LISTENER_H
#include <nw4r/types_nw4r.h>

#include <nw4r/math.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {

/**
 * @~english @brief Class for representing a listening point (listener) within a
 * 3D space.
 * @~japanese @brief
 * 3D空間内でのリスニングポイント（リスナー）を表現するためのクラス。
 */
class Sound3DListener {
public:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     */
    Sound3DListener();

    /**
     * @~english @brief Gets the listener matrix.
     * @~japanese @brief リスナー行列を取得する。
     *
     * @~english @return Listener matrix
     * @~japanese @return リスナー行列
     */
    const math::MTX34& GetMatrix() const {
        return mMtx;
    }
    /**
     * @~english @brief Sets the listener matrix.
     * @~japanese @brief リスナー行列を設定する。
     *
     * @~english @param mtx Reference to constant matrix
     * @~japanese @param mtx 定数の行列への参照
     */
    void SetMatrix(const math::MTX34& mtx);

    const math::VEC3& GetPosition() const {
        return mPosition;
    }

    /**
     * @~english @brief Gets a listener's interior size.
     * @~japanese @brief リスナーのインテリアサイズを取得する。
     *
     * @~english @return Interior size
     * @~japanese @return インテリアサイズ
     */
    f32 GetInteriorSize() const {
        return mInteriorSize;
    }
    /**
     * @~english @brief Sets a listener's interior size.
     * @~japanese @brief リスナーのインテリアサイズを設定する。
     * @~english @details The interior size is the area around the listener
     * where the pan and surround pan differ from each other between the centre
     * and the edge (radius).
     * @~japanese @details
     * インテリアサイズは、リスナーをめぐって、中心と辺（半径）に対するパンとサラウンドパンが違うという面積。
     *
     * @~english @param size New interior size
     * @~japanese @param size 新しいインテリアサイズ
     */
    void SetInteriorSize(f32 size);

    f32 GetMaxVolumeDistance() const {
        return mMaxVolumeDistance;
    }
    void SetMaxVolumeDistance(f32 distance);

    f32 GetUnitDistance() const {
        return mUnitDistance;
    }
    void SetUnitDistance(f32 distance);

private:
    void CalcPositionFromMatrix(const math::MTX34& mtx, math::VEC3* pos);

    math::MTX34 mMtx;           // at 0x0
    math::VEC3 mPosition;       // at 0x30
    math::VEC3 mVelocity;       // at 0x3C
    f32 mInteriorSize;          // at 0x48
    f32 mMaxVolumeDistance;     // at 0x4C
    f32 mUnitDistance;          // at 0x50
    u32 mUserParam;             // at 0x54
    bool mResetMatrixFlag;      // at 0x58
    f32 mUnitBiquadFilterValue; // at 0x5C
    f32 mMaxBiquadFilterValue;  // at 0x60
public:
    NW4R_UT_LINKLIST_NODE_DECL(); // at 0x64
};

} // namespace snd
} // namespace nw4r

#endif
