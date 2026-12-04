#ifndef NW4R_LYT_TEXTBOX_H
#define NW4R_LYT_TEXTBOX_H
#include <nw4r/types_nw4r.h>

#include <nw4r/lyt/common.h>
#include <nw4r/lyt/pane.h>
#include <nw4r/lyt/types.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace lyt {

// Forward declarations
struct ResBlockSet;

/******************************************************************************
 *
 * TextColor
 *
 ******************************************************************************/
enum TextColor {
    TEXTCOLOR_TOP,
    TEXTCOLOR_BOTTOM,

    TEXTCOLOR_MAX
};

namespace res {

/******************************************************************************
 *
 * TXT1 binary layout
 *
 ******************************************************************************/
struct TextBox : Pane {
    static const u32 SIGNATURE = FOURCC('t', 'x', 't', '1');

    u16 textBufBytes;             // at 0x4C
    u16 textStrBytes;             // at 0x4E
    u16 materialIdx;              // at 0x50
    u16 fontIdx;                  // at 0x52
    u8 textPosition;              // at 0x54
    u8 textAlignment;             // at 0x55
    u8 PADDING_0x56[0x58 - 0x56]; // at 0x56
    u32 textStrOffset;            // at 0x58
    u32 textCols[TEXTCOLOR_MAX];  // at 0x5C
    Size fontSize;                // at 0x64
    f32 charSpace;                // at 0x6C
    f32 lineSpace;                // at 0x70
};

} // namespace res

/**
 * @~english @brief Pane that displays textboxes.
 * @~japanese @brief テキストボックスを表示するペイン。
 */
class TextBox : public Pane {
public:
    NW4R_UT_RTTI_DECL(TextBox);

public:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     *
     * @~english @param pBlock Pointer to textbox resources
     * @~japanese @param pBlock テキストボックスリソースへのポインタ
     * @param resBlockSet
     */
    TextBox(const res::TextBox* pBlock, const ResBlockSet& resBlockSet);
    /**
     * @~english @brief Destructor
     * @~japanese @brief デストラクタ
     */
    virtual ~TextBox(); // at 0x8

    /**
     * @~english @brief Performs the self-rendering process.
     * @~japanese @brief 自身の描画処理を行う。
     *
     * @~english @param drawInfo Reference to rendering information
     * @~japanese @param drawInfo 描画情報への参照
     */
    virtual void DrawSelf(const DrawInfo& drawInfo); // at 0x18

    virtual ut::Color GetVtxColor(u32 idx) const;       // at 0x24
    virtual void SetVtxColor(u32 idx, ut::Color color); // at 0x28

    virtual u8 GetVtxColorElement(u32 idx) const;       // at 0x34
    virtual void SetVtxColorElement(u32 idx, u8 value); // at 0x38

    /**
     * @~english @brief Allocates a string buffer as large as the specified
     * character count.
     * @~japanese @brief 文字列用バッファを指定した文字数分確保する。
     * @~english @note The buffer is stored in mTextBuf, and its length is
     * stored in mTextBufBytes.
     * @~japanese @note バッファは mTextBuf に格納し、バッファの長さは
     * mTextBufBytes に格納する。
     *
     * @~english @param minLen Length of the string buffer
     * @~japanese @param minLen 文字列用バッファの長さ
     */
    virtual void AllocStringBuffer(u16 minLen); // at 0x64
    /**
     * @~english @brief Deallocates the textbox's string buffer.
     * @~japanese @brief テキストボックスの文字列用バッファを解放する。
     */
    virtual void FreeStringBuffer(); // at 0x68
    u16 GetStringBufferLength() const;

    virtual u16 SetString(const wchar_t* pStr, u16 pos = 0);      // at 0x6C
    virtual u16 SetString(const wchar_t* pStr, u16 pos, u16 len); // at 0x70

    ut::Rect GetTextDrawRect(const DrawInfo& rInfo) const;
    ut::Rect GetTextDrawRect(ut::WideTextWriter* pWriter) const;

    const wchar_t* GetString() const {
        return mTextBuf;
    }
    const wchar_t* GetStringBuffer() const {
        return mTextBuf;
    }

    const ut::Font* GetFont() const;
    void SetFont(const ut::Font* pFont);

    ut::Color GetTextColor(u32 idx) const {
        return mTextColors[idx];
    }
    void SetTextColor(u32 idx, ut::Color color) {
        mTextColors[idx] = color;
    }

    const Size& GetFontSize() const {
        return mFontSize;
    }
    void SetFontSize(const Size& rFontSize) {
        mFontSize = rFontSize;
    }

    f32 GetLineSpace() const {
        return mLineSpace;
    }
    void SetLineSpace(f32 space) {
        mLineSpace = space;
    }

    f32 GetCharSpace() const {
        return mCharSpace;
    }
    void SetCharSpace(f32 space) {
        mCharSpace = space;
    }

    ut::WideTagProcessor* GetTagProcessor() const {
        return mpTagProcessor;
    }
    void SetTagProcessor(ut::WideTagProcessor* pProcessor) {
        mpTagProcessor = pProcessor;
    }

    u8 GetTextPositionH() const {
        return detail::GetHorizontalPosition(mTextPosition);
    }
    void SetTextPositionH(u8 value) {
        detail::SetHorizontalPosition(&mTextPosition, value);
    }

    u8 GetTextPositionV() const {
        return detail::GetVerticalPosition(mTextPosition);
    }
    void SetTextPositionV(u8 value) {
        detail::SetVerticalPosition(&mTextPosition, value);
    }

    u8 GetTextAlignment() const {
        return mBits.textAlignment;
    }

    f32 GetTextMagH() const;
    f32 GetTextMagV() const;

    u32 MakeDrawFlag() const;

protected:
    f32 GetTextAlignMag() const;
    virtual void LoadMtx(const DrawInfo& drawInfo);

protected:
    wchar_t* mTextBuf;                    // at 0xD4
    ut::Color mTextColors[TEXTCOLOR_MAX]; // at 0xD8

    const ut::Font* mpFont; // at 0xE0
    Size mFontSize;         // at 0xE4
    f32 mLineSpace;         // at 0xEC
    f32 mCharSpace;         // at 0xF0

    ut::WideTagProcessor* mpTagProcessor; // at 0xF4
    u16 mTextBufBytes;                    // at 0xF8
    u16 mTextLen;                         // at 0xFA
    u8 mTextPosition;                     // at 0xFC

    struct {
        u8 bAllocFont : 1;
        u8 textAlignment : 2;
    } mBits; // at 0xFD

private:
    void Init(u16 len);

    u16 SetStringImpl(const wchar_t* str, u16 dstIdx, u32 strLen);
};

} // namespace lyt
} // namespace nw4r

#endif
