#ifndef KEY_TI_TEXTDRAWER_H
#define KEY_TI_TEXTDRAWER_H

#include <nw4r/lyt.h>
#include <nw4r/ut.h>

namespace textinput {
namespace textdrawer {

class Base : public nw4r::ut::CharWriter {
public:
    typedef struct {
        f32 xOrig;
        f32 yOrig;
        f32 wd;
        f32 ht;
        f32 nearZ;
        f32 farZ;
    } ViewPort;

    typedef struct {
        u32 cursorPos;
        f32 cursorX;
        f32 cursorY;
    } CursorPos;

    typedef struct {
        nw4r::ut::Rect rect;
        wchar_t wc;
    } DrawInfo;

public:
    Base()
        : mpWCString(NULL),
          mStartPos(0),
          mEndPos(0xFFFF),
          mEndPosX(NULL),
          mEndPosY(NULL),
          mVIWidth(640.0f),
          mLineNum(NULL),
          mLineSpace(NULL),
          mCharSpace(NULL),
          m4x3(FALSE),
          mAvailableCharSpace(FALSE),
          mPastCursorEndX(NULL),
          mPastCursorEndY(NULL),
          mLineDrawStartY(NULL),
          mDrawModifyStartLine(NULL),
          mDrawModifyEndLine(NULL),
          mDrawCacheStartLine(NULL),
          mDrawCacheEndLine(NULL),
          mDrawCacheStartPos(NULL),
          mDrawCacheEndPos(NULL),
          mCursorLine(NULL),
          mEnableDrawCache(FALSE),
          mEnableCursorCache(FALSE),
          mDepositDirtyCache(TRUE),
          mSecretMode(FALSE) {
        std::memset(&mCursorCache, 0, sizeof(mCursorCache));
    }
    virtual void create(MEMAllocator* pAllocator);

    virtual void draw(CursorPos* pCursorPos = NULL);
    virtual void draw() {}

    virtual void setDrawString(const wchar_t* pWCString, u32 startPos = 0,
                               u32 endPos = 0xFFFF);

    virtual void setAspectRatio(bool b4x3);

    virtual void setVIWidth(f32 viWidth) {
        mVIWidth = viWidth;
    }

    virtual void beginDraw(const nw4r::ut::Rect& rRect);
    virtual void endDraw();

    virtual f32 getLineHeight();

    virtual void setFont(const nw4r::ut::Font& rFont);

    virtual f32 getWidth(const wchar_t* sz);

    virtual int getLine() {
        return mLineNum + 1;
    }

    virtual nw4r::math::VEC2 getScale() const = 0;

    virtual void setSecretModeOn(bool secretMode) {
        mSecretMode = secretMode;
    }

protected:
    virtual void doBeforeDrawProcess(const wchar_t*, u32, const DrawInfo&) {}
    virtual void doAfterDrawProcess(const wchar_t*, u32, const DrawInfo&) {}
    virtual void preDraw(u32) {}
    virtual void finishDraw(u32) {}

    virtual void doLineFeed() {
        ++mLineNum;
    }

    virtual void put(wchar_t wc);

    virtual void procCursor(CursorPos* pCursorPos, s32 presentLine);
    virtual bool onCursor(CursorPos*) {
        return FALSE;
    }
    virtual void makeUpCursorPos(CursorPos* pCursorPos, u32 pos,
                                 s32 scopeStartLine, s32 scopeEndLine);
    virtual void drawCursor(f32, f32) {}

    virtual void calcRect(DrawInfo& rDrawInfo);
    virtual u32 getStartPos() const {
        return mStartPos;
    }
    virtual u32 getEndPos() const {
        return mEndPos;
    }

    virtual void setDrawModifyScopeLine(s32 startLine, s32 endLine);
    virtual void setDrawCacheScopeLine(s32 startLine, s32 endLine);
    virtual void modifyCursorCache(s32 cursorLine, u32 cursorPos,
                                   f32 cursorStartX, f32 cursorStartY,
                                   f32 cursorEndX, f32 cursorEndY);
    virtual bool isEnableCursorCache() const {
        return mEnableCursorCache;
    }

    virtual s32 getDrawModifyStartLine() const {
        return mDrawModifyStartLine;
    }
    virtual s32 getDrawModifyEndLine() const {
        return mDrawModifyEndLine;
    }

    virtual s32 getDrawCacheStartPos() const {
        return mEnableDrawCache ? mDrawCacheStartPos : 0x7FFFFFFF;
    }

public:
    virtual void dirtyDrawCache() {
        mEnableDrawCache = FALSE;
    }
    virtual void dirtyCursorCache() {
        mEnableCursorCache = FALSE;
    }

protected:
    const wchar_t* mpWCString;            //!< // at 0x50
    ViewPort mOldViewPort;                //!< // at 0x54
    f32 mOldProjection[GX_PROJECTION_SZ]; //!< // at 0x6C
    nw4r::ut::Rect mProjectRect;          //!< // at 0x88
    f32 mVIWidth;                         //!< // at 0x98
    bool m4x3;                            //!< // at 0x9C
    bool mAvailableCharSpace;             //!< // at 0x9D
    int mLineNum;                         //!< // at 0xA0
    f32 mLineSpace;                       //!< // at 0xA4
    f32 mCharSpace;                       //!< // at 0xA8
    nw4r::lyt::Size mFontSize;            //!< // at 0xAC
    f32 mEndPosX;                         //!< // at 0xB4
    f32 mEndPosY;                         //!< // at 0xB8

private:
    u32 mStartPos;            //!< // at 0xBC
    u32 mEndPos;              //!< // at 0xC0
    u32 mDrawPos;             //!< // at 0xC4
    bool mSecretMode;         //!< // at 0xC8
    s32 mDrawModifyStartLine; //!< // at 0xCC
    s32 mDrawModifyEndLine;   //!< // at 0xD0
    s32 mDrawCacheStartLine;  //!< // at 0xD4
    s32 mDrawCacheEndLine;    //!< // at 0xD8
    s32 mDrawCacheStartPos;   //!< // at 0xDC
    s32 mDrawCacheEndPos;     //!< // at 0xE0
    bool mEnableDrawCache;    //!< // at 0xE4
    f32 mPastCursorEndX;      //!< // at 0xE8
    f32 mPastCursorEndY;      //!< // at 0xEC
    f32 mLineDrawStartY;      //!< // at 0xF0
    s32 mCursorLine;          //!< // at 0xF4
    CursorPos mCursorCache;   //!< // at 0xF8
    bool mEnableCursorCache;  //!< // at 0x104
    bool mDepositDirtyCache;  //!< // at 0x105
};

} // namespace textdrawer
} // namespace textinput

#endif
