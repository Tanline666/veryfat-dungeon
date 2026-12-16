#ifndef NW4R_G3D_CAMERA_H
#define NW4R_G3D_CAMERA_H
#include <nw4r/types_nw4r.h>

#include <nw4r/g3d/res/rescommon.h>
#include <nw4r/math.h>

#include <revolution/MTX.h>

namespace nw4r {
namespace g3d {

/**
 * @~english @brief Camera data struct.
 * @~japanese @brief カメラデータのストラクト。
 */
struct CameraData {
    enum Flag {
        FLAG_CAM_LOOKAT = (1 << 0),
        FLAG_CAM_ROTATE = (1 << 1),
        FLAG_CAM_AIM = (1 << 2),
        FLAG_CAM_MTX_READY = (1 << 3),

        FLAG_PROJ_FRUSTUM = (1 << 4),
        FLAG_PROJ_PERSP = (1 << 5),
        FLAG_PROJ_ORTHO = (1 << 6),
        FLAG_PROJ_MTX_READY = (1 << 7),

        FLAG_VI_ODD_FIELD = (1 << 8),
    };

    math::MTX34 cameraMtx;     // at 0x0
    math::MTX44 projMtx;       // at 0x30
    u32 flags;                 // at 0x70
    math::VEC3 cameraPos;      // at 0x74
    math::VEC3 cameraUp;       // at 0x80
    math::VEC3 cameraTarget;   // at 0x8C
    math::VEC3 cameraRotate;   // at 0x98
    f32 cameraTwist;           // at 0xA4
    GXProjectionType projType; // at 0xA8
    f32 projFovy;              // at 0xAC
    f32 projAspect;            // at 0xB0
    f32 projNear;              // at 0xB4
    f32 projFar;               // at 0xB8
    f32 projTop;               // at 0xBC
    f32 projBottom;            // at 0xC0
    f32 projLeft;              // at 0xC4
    f32 projRight;             // at 0xC8
    f32 lightScaleS;           // at 0xCC
    f32 lightScaleT;           // at 0xD0
    f32 lightTransS;           // at 0xD4
    f32 lightTransT;           // at 0xD8
    math::VEC2 viewportOrigin; // at 0xDC
    math::VEC2 viewportSize;   // at 0xE4
    f32 viewportNear;          // at 0xEC
    f32 viewportFar;           // at 0xF0
    u32 scissorX;              // at 0xF4
    u32 scissorY;              // at 0xF8
    u32 scissorWidth;          // at 0xFC
    u32 scissorHeight;         // at 0x100
    s32 scissorOffsetX;        // at 0x104
    s32 scissorOffsetY;        // at 0x108
};

/**
 * @~english @brief Class for accessing camera data.
 * @~japanese @brief カメラデータをアクセスするためのクラス。
 */
class Camera : public ResCommon<CameraData> {
public:
    /**
     * @~english @brief Specifies how the camera posture is represented.
     * @~japanese @brief カメラ姿勢の表現方法を指定する。
     */
    enum PostureType { POSTURE_LOOKAT, POSTURE_ROTATE, POSTURE_AIM };

    /**
     * @~english @brief Struct for storing camera posture info.
     * @~japanese @brief カメラ姿勢情報を格納するストラクト。
     */
    struct PostureInfo {
        PostureType tp;          // at 0x0
        math::VEC3 cameraUp;     // at 0x4
        math::VEC3 cameraTarget; // at 0x10
        math::VEC3 cameraRotate; // at 0x1C
        f32 cameraTwist;         // at 0x28
    };

public:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     *
     * @~english @param pData Pointer to camera data
     * @~japanese @param pData カメラデータへのポインタ
     */
    explicit Camera(CameraData* pData);

    /**
     * @~english @brief Initializes camera data.
     * @~japanese @brief カメラデータを初期化する。
     */
    void Init();
    /**
     * @~english @brief Initializes camera data.
     * @~japanese @brief カメラデータを初期化する。
     *
     * @~english @param efbWidth Embedded frame buffer width
     * @~japanese @param efbWidth 混載フレームバッファの幅
     * @~english @param efbHeight Embedded frame buffer height
     * @~japanese @param efbHeight 混載フレームバッファの高さ
     * @~english @param xfbWidth External frame buffer width
     * @~japanese @param xfbWidth 外部フレームバッファの幅
     * @~english @param xfbHeight External frame buffer height
     * @~japanese @param xfbHeight 外部フレームバッファの高さ
     * @~english @param viWidth On-screen image width
     * @~japanese @param viWidth 画面上でのイメージの幅
     * @~english @param viHeight On-screen image height
     * @~japanese @param viHeight 画面上でのイメージの高さ
     */
    void Init(u16 efbWidth, u16 efbHeight, u16 xfbWidth, u16 xfbHeight,
              u16 viWidth, u16 viHeight);

    /**
     * @~english @brief Sets the camera position.
     * @~japanese @brief カメラ位置を設定する。
     *
     * @~english @param x New camera position's x coordinate
     * @~japanese @param x 新しいカメラ位置のx座軸
     * @~english @param y New camera position's y coordinate
     * @~japanese @param y 新しいカメラ位置のy座軸
     * @~english @param z New camera position's z coordinate
     * @~japanese @param z 新しいカメラ位置のz座軸
     */
    void SetPosition(f32 x, f32 y, f32 z);
    /**
     * @~english @brief Sets the camera position.
     * @~japanese @brief カメラ位置を設定する。
     *
     * @~english @param rPos Reference to new camera position vector
     * @~japanese @param rPos 新しいカメラ位置のベクトルへの参照
     */
    void SetPosition(const math::VEC3& rPos);

    /**
     * @~english @brief Sets the camera posture.
     * @~japanese @brief カメラ姿勢を設定する。
     *
     * @~english @param rInfo Reference to new camera posture info struct
     * @~japanese @param rInfo 新しいカメラ姿勢情報ストラクトへの参照
     */
    void SetPosture(const PostureInfo& rInfo);
    /**
     * @~english @brief Directly sets the camera matrix.
     * @~japanese @brief カメラ行列を直接設定する。
     *
     * @~english @param mtx Reference to camera matrix
     * @~japanese @param mtx カメラ行列への参照
     */
    void SetCameraMtxDirectly(const math::MTX34& mtx);
    /**
     * @~english @brief Sets the perspective projection using the viewing angle
     * and aspect ratio.
     * @~japanese @brief 透視射影を視野角とアスペクト比から設定する。
     *
     * @~english @param fovy Vertical direction of viewing angle in degrees
     * @~japanese @param fovy 度数法単位での視野角の縦方向
     * @~english @param aspect Aspect ratio expressed as a fraction
     * @~japanese @param aspect 小数で表したアスペクト比
     * @~english @param near Distance to the near clipping plane
     * @~japanese @param near ニアクリッピング面までの距離
     * @~english @param far Distance to the far clipping plane
     * @~japanese @param far ファークリッピング面までの距離
     */
    void SetPerspective(f32 fovy, f32 aspect, f32 near, f32 far);
    /**
     * @~english @brief Sets the parameters for orthographic projection.
     * @~japanese @brief 正射影のためのパラメータを設定する。
     *
     * @~english @param top Y-coordinate for the top edge of the view volume in
     * the near clipping plane
     * @~japanese @param top ニアクリッピング面での視体積上辺のY座標
     * @~english @param bottom Y-coordinate for the bottom edge of the view
     * volume in the near clipping plane
     * @~japanese @param bottom ニアクリッピング面での視体積下辺のY座標
     * @~english @param left X-coordinate for the left edge of the view
     * volume in the near clipping plane
     * @~japanese @param left ニアクリッピング面での視体積左辺のX座標
     * @~english @param right X-coordinate for the right edge of the view
     * volume in the near clipping plane
     * @~japanese @param right ニアクリッピング面での視体積右辺のX座標
     * @~english @param near Distance to the near clipping plane
     * @~japanese @param near ニアクリッピング面までの距離
     * @~english @param far Distance to the far clipping plane
     * @~japanese @param far ファークリッピング面までの距離
     */
    void SetOrtho(f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far);
    /**
     * @~english @brief Directly sets the camera's projection matrix.
     * @~japanese @brief カメラの射影行列を直接設定する。
     *
     * @~english @param mtx Pointer to projection matrix
     * @~japanese @param mtx 射影行列へのポインタ
     */
    void SetProjectionMtxDirectly(const math::MTX44* mtx);

    /**
     * @~english @brief Sets the scissor box parameters.
     * @~japanese @brief シザリング矩形のパラメータを設定する。
     *
     * @~english @param xOrigin X-coordinate of the scissor box origin point
     * @~japanese @param xOrigin シザリング矩形原点のX座軸
     * @~english @param yOrigin Y-coordinate of the scissor box origin point
     * @~japanese @param yOrigin シザリング矩形原点のY座軸
     * @~english @param width Scissor box width
     * @~japanese @param width シザリング矩形の幅
     * @~english @param height Scissor box height
     * @~japanese @param height シザリング矩形の高さ
     */
    void SetScissor(u32 xOrigin, u32 yOrigin, u32 width, u32 height);
    void SetScissorBoxOffset(s32 xOffset, s32 yOffset);

    /**
     * @~english @brief Sets the viewport and scissor box parameters.
     * @~japanese @brief ビューポートとシザリング矩形のパラメータを設定する。
     *
     * @~english @param xOrigin X-coordinate of the viewport origin point
     * @~japanese @param xOrigin ビューポート原点のX座軸
     * @~english @param yOrigin Y-coordinate of the viewport origin point
     * @~japanese @param yOrigin ビューポート原点のY座軸
     * @~english @param width Viewport width
     * @~japanese @param width ビューポートの幅
     * @~english @param height Viewport height
     * @~japanese @param height ビューポートの高さ
     */
    void SetViewport(f32 xOrigin, f32 yOrigin, f32 width, f32 height);
    /**
     * @~english @brief Sets the distance to the near and far clipping planes
     * within the viewport.
     * @~japanese @brief
     * ビューポートでのニアとファークリッピング面までの距離を設定する。
     *
     * @~english @param near Distance to the near clipping plane
     * @~japanese @param near ニアクリッピング面までの距離
     * @~english @param far Distance to the far clipping plane
     * @~japanese @param far ファークリッピング面までの距離
     */
    void SetViewportZRange(f32 near, f32 far);
    /**
     * @~english @brief Gets the camera viewport parameters.
     * @~japanese @brief カメラのビューポートパラメータを取得する。
     *
     * @~english @param[out] xOrigin Pointer to buffer storing x-coordinate of
     * the viewport origin point
     * @~japanese @param[out] xOrigin ビューポート原点の X
     * 座軸を格納するバッファへのポインタ
     * @~english @param[out] yOrigin Pointer to buffer storing y-coordinate of
     * the viewport origin point
     * @~japanese @param[out] yOrigin ビューポート原点の Y
     * 座軸を格納するバッファへのポインタ
     * @~english @param[out] width Pointer to buffer storing viewport width
     * @~japanese @param[out] width
     * ビューポートの幅を格納するバッファへのポインタ
     * @~english @param[out] height Pointer to buffer storing viewport height
     * @~japanese @param[out] height
     * ビューポートの高さを格納するバッファへのポインタ
     * @~english @param[out] near Pointer to buffer storing distance to the near
     * clipping plane
     * @~japanese @param[out] near
     * ニアクリッピング面までの距離を格納するバッファへのポインタ
     * @~english @param[out] far Pointer to buffer storing distance to the far
     * clipping plane
     * @~japanese @param[out] far
     * ファークリッピング面までの距離を格納するバッファへのポインタ
     */
    void GetViewport(f32* xOrigin, f32* yOrigin, f32* width, f32* height,
                     f32* near, f32* far) const;

    /**
     * @~english @brief Gets the camera matrix.
     * @~japanese @brief カメラ行列を取得する。
     *
     * @~english @param[out] pMtx Pointer to buffer storing camera matrix
     * @~japanese @param[out] pMtx カメラ行列を格納するバッファへのポインタ
     */
    void GetCameraMtx(math::MTX34* pMtx) const;
    /**
     * @~english @brief Gets the projection matrix.
     * @~japanese @brief 射影行列を取得する。
     *
     * @~english @param[out] pMtx Pointer to buffer storing projection matrix
     * @~japanese @param[out] pMtx 射影行列を格納するバッファへのポインタ
     */
    void GetProjectionMtx(math::MTX44* pMtx) const;
    /**
     * @~english @brief Gets the projection texture matrix.
     * @~japanese @brief 射影テクスチャ行列を取得する。
     *
     * @~english @param[out] pMtx Pointer to buffer storing projection texture
     * matrix
     * @~japanese @param[out] pMtx
     * 射影テクスチャ行列を格納するバッファへのポインタ
     */
    void GetProjectionTexMtx(math::MTX34* pMtx) const;
    /**
     * @~english @brief Gets the matrix used for normal vector processing.
     * @~japanese @brief 法線ベクトル処理用の行列を取得する。
     * @~english @details Said matrix is used when performing environmental
     * mapping.
     * @~japanese @details その行列は、環境マップする時に使うことです。
     *
     * @~english @param[out] pMtx Pointer to buffer storing matrix
     * @~japanese @param[out] pMtx 行列を格納するバッファへのポインタ
     */
    void GetEnvironmentTexMtx(math::MTX34* pMtx) const;

    void GXSetViewport() const;
    void GXSetProjection() const;
    void GXSetScissor() const;
    void GXSetScissorBoxOffset() const;

    /**
     * @~english @brief Gets the camera's projection type.
     * @~japanese @brief カメラの射影タイプを取得する。
     *
     * @~english @return Projection type
     * @~japanese @return 射影タイプ
     */
    GXProjectionType GetProjectionType() const {
        return ref().projType;
    }

private:
    void UpdateCameraMtx() const;
    void UpdateProjectionMtx() const;
};

} // namespace g3d
} // namespace nw4r

#endif
