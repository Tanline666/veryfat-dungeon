#include <nw4r/lyt.h>
#include <nw4r/ut.h>

#include <cstring>
#include <cwchar>

namespace nw4r {
namespace lyt {

NW4R_UT_RTTI_DEF_DERIVED(TextBox, Pane);

/******************************************************************************
 *
 * Utility functions
 *
 ******************************************************************************/
namespace {

using namespace nw4r;
using namespace nw4r::lyt;

inline u8 ClampColor(s16 value) {
    return value < 0 ? 0 : (value > 255 ? 255 : value);
}

ut::Color GetColor(const GXColorS10& rColor16) {
    GXColor color8 = {ClampColor(rColor16.r), ClampColor(rColor16.g),
                      ClampColor(rColor16.b), ClampColor(rColor16.a)};

    return ut::Color(color8);
}

void ReverseYAxis(nw4r::math::MTX34* pMtx) {
    pMtx->m[0][1] = -pMtx->m[0][1];
    pMtx->m[1][1] = -pMtx->m[1][1];
    pMtx->m[2][1] = -pMtx->m[2][1];
}

template <typename T>
int CalcLineRectImpl(ut::Rect* pRect, ut::TextWriterBase<T>* pTextWriter,
                     const T* str, int length, f32 maxWidth, bool* pbOver) {
    using namespace ut;
    typedef TagProcessorBase<T> TagProcessor;

    PrintContext<T> context = {pTextWriter, str, 0, 0, 0};
    const Font* font = pTextWriter->GetFont();
    f32 x = 0;
    bool bCharSpace = FALSE;

    CharStrmReader reader = font->GetCharStrmReader();
    const T* prStrPos = reinterpret_cast<const T*>(reader.GetCurrentPos());

    pRect->left = 0;
    pRect->right = 0;
    pRect->top = Min(0.0f, pTextWriter->GetLineHeight());
    pRect->bottom = Max(0.0f, pTextWriter->GetLineHeight());
    *pbOver = FALSE;

    reader.Set(str);

    Rect prMaxRect = *pRect;

    for (u16 code = reader.Next();
         reinterpret_cast<const T*>(reader.GetCurrentPos()) - str <= length;
         prStrPos = reinterpret_cast<const T*>(reader.GetCurrentPos()),
             code = reader.Next(), prMaxRect = *pRect) {
        if (code < ' ') {
            typename TagProcessor::Operation operation;
            Rect rect(x, 0, 0, 0);

            context.str = reinterpret_cast<const T*>(reader.GetCurrentPos());
            context.flags = 0;
            context.flags |= bCharSpace ? FALSE : TRUE;
            pTextWriter->SetCursorX(x);

            operation =
                pTextWriter->GetTagProcessor()->CalcRect(&rect, code, &context);

            reader.Set(context.str);

            pRect->left = Min(pRect->left, rect.left);
            pRect->top = Min(pRect->top, rect.top);
            pRect->right = Max(pRect->right, rect.right);
            pRect->bottom = Max(pRect->bottom, rect.bottom);

            x = pTextWriter->GetCursorX();
            if (pRect->GetWidth() > maxWidth) {
                *pbOver = TRUE;
                break;
            }

            if (operation == TagProcessor::OPERATION_END_DRAW) {
                return length;
            } else if (operation == TagProcessor::OPERATION_NO_CHAR_SPACE) {
                bCharSpace = FALSE;
            } else if (operation == TagProcessor::OPERATION_CHAR_SPACE) {
                bCharSpace = TRUE;
            } else if (operation == TagProcessor::OPERATION_NEXT_LINE) {
                break;
            }
        } else {
            if (bCharSpace) {
                x += pTextWriter->GetCharSpace();
            }
            bCharSpace = TRUE;

            if (pTextWriter->IsWidthFixed()) {
                x += pTextWriter->GetFixedWidth();
            } else {
                x += pTextWriter->GetFont()->GetCharWidth(code) *
                     pTextWriter->GetScaleH();
            }

            pRect->left = Min(pRect->left, x);
            pRect->right = Max(pRect->right, x);
            if (pRect->GetWidth() > maxWidth) {
                *pbOver = TRUE;
                break;
            }
        }
    }

    if (*pbOver) {
        if (prStrPos != 0) {
            *pRect = prMaxRect;
            return prStrPos - str;
        }
    }

    return reinterpret_cast<const T*>(reader.GetCurrentPos()) - str;
}

template <typename T>
void CalcStringRectImpl(ut::Rect* pRect, ut::TextWriterBase<T>* pTextWriter,
                        const T* str, int length, f32 maxWidth) {
    NW4R_POINTER_ASSERT(pTextWriter, 231);
    NW4R_POINTER_ASSERT(pRect, 232);
    NW4R_POINTER_ASSERT(str, 233);
    NW4R_MIN_ASSERT(length, 0, 234);

    using namespace ut;

    int remain = length;
    const T* pos = str;

    pRect->left = 0;
    pRect->right = 0;
    pRect->top = 0;
    pRect->bottom = 0;

    pTextWriter->SetCursor(0, 0);

    do {
        Rect rect;
        bool bOver;
        int read =
            CalcLineRectImpl(&rect, pTextWriter, pos, remain, maxWidth, &bOver);
        pos += read;
        remain -= read;

        pRect->left = Min(pRect->left, rect.left);
        pRect->top = Min(pRect->top, rect.top);
        pRect->right = Max(pRect->right, rect.right);
        pRect->bottom = Max(pRect->bottom, rect.bottom);

        if (bOver) {
            CalcLineRectImpl(&rect, pTextWriter, L"\n", 1, maxWidth, &bOver);
            pRect->left = Min(pRect->left, rect.left);
            pRect->top = Min(pRect->top, rect.top);
            pRect->right = Max(pRect->right, rect.right);
            pRect->bottom = Max(pRect->bottom, rect.bottom);
        }

    } while (remain > 0);
}

template <typename T>
int CalcLineStrNum(f32* pWidth, ut::TextWriterBase<T>* pTextWriter,
                   const T* str, int length, f32 maxWidth, bool* pbOver) {
    ut::Rect rect;
    ut::TextWriterBase<T> myCopy = *pTextWriter;

    myCopy.SetCursor(0, 0);
    int ret = CalcLineRectImpl(&rect, &myCopy, str, length, maxWidth, pbOver);
    *pWidth = rect.GetWidth();

    return ret;
}

template <typename T>
void CalcStringRect(ut::Rect* pRect, ut::TextWriterBase<T>* pTextWriter,
                    const T* str, int length, f32 maxWidth) {
    NW4R_POINTER_ASSERT(pTextWriter, 330);
    NW4R_POINTER_ASSERT(pRect, 331);
    NW4R_POINTER_ASSERT(str, 332);
    NW4R_MIN_ASSERT(length, 0, 333);

    using namespace ut;

    TextWriterBase<T> myCopy = *pTextWriter;

    CalcStringRectImpl(pRect, &myCopy, str, length, maxWidth);
}

} // namespace

/******************************************************************************
 *
 * TextBox
 *
 ******************************************************************************/

TextBox::TextBox(const res::TextBox* pBlock, const ResBlockSet& resBlockSet)
    : Pane(pBlock) {

    u16 allocStrBufLen = pBlock->textBufBytes / sizeof(wchar_t);
    if (allocStrBufLen > 0) {
        allocStrBufLen--;
    }

    Init(allocStrBufLen);

    if (pBlock->textStrBytes >= sizeof(wchar_t) && mTextBuf != NULL) {
        const wchar_t* const pBlockText =
            detail::ConvertOffsToPtr<wchar_t>(pBlock, pBlock->textStrOffset);

        u16 resStrLen = pBlock->textStrBytes / sizeof(wchar_t) - 1;
        SetString(pBlockText, 0, resStrLen);
    }

    for (int i = 0; i < TEXTCOLOR_MAX; i++) {
        mTextColors[i] = pBlock->textCols[i];
    }

    mFontSize = pBlock->fontSize;
    mTextPosition = pBlock->textPosition;
    mBits.textAlignment = pBlock->textAlignment;
    mCharSpace = pBlock->charSpace;
    mLineSpace = pBlock->lineSpace;

    NW4R_NULL_ASSERT(resBlockSet.pFontList, 413);
    NW4R_ASSERT(pBlock->fontIdx < resBlockSet.pFontList->fontNum, 414);

    const res::Font* const fonts = detail::ConvertOffsToPtr<res::Font>(
        resBlockSet.pFontList, sizeof(res::FontList));

    const char* const fontName = detail::ConvertOffsToPtr<char>(
        fonts, fonts[pBlock->fontIdx].nameStrOffset);

    if (ut::Font* pFont = resBlockSet.pResAccessor->GetFont(fontName)) {
        mpFont = pFont;
    } else if (void* fontRes =
                   resBlockSet.pResAccessor->GetResource('font', fontName)) {
        if (ut::ResFont* pResFont = Layout::NewObj<ut::ResFont>()) {
            bool bSuccess = pResFont->SetResource(fontRes);
            NW4R_ASSERTMSG(bSuccess, 427, "Fail to load ResFont.");

            mpFont = pResFont;
            mBits.bAllocFont = TRUE;
        }
    }

    {
        NW4R_NULL_ASSERT(resBlockSet.pMaterialList, 436);
        const u32* const matOffsTbl = detail::ConvertOffsToPtr<u32>(
            resBlockSet.pMaterialList, sizeof(*resBlockSet.pMaterialList));
        const res::Material* const pResMaterial =
            detail::ConvertOffsToPtr<res::Material>(
                resBlockSet.pMaterialList, matOffsTbl[pBlock->materialIdx]);
        mpMaterial = Layout::NewObj<Material>(pResMaterial, resBlockSet);
    }
}

void TextBox::Init(u16 len) {
    mTextBuf = NULL;
    mTextBufBytes = 0;
    mTextLen = 0;

    mpFont = NULL;
    mFontSize = Size(0.0f, 0.0f);

    SetTextPositionH(HORIZONTALPOSITION_CENTER);
    SetTextPositionV(VERTICALPOSITION_CENTER);

    mLineSpace = 0.0f;
    mCharSpace = 0.0f;

    mpTagProcessor = NULL;

    std::memset(&mBits, 0, sizeof(mBits));

    if (len > 0) {
        AllocStringBuffer(len);
    }
}

TextBox::~TextBox() {
    SetFont(NULL);

    if (mpMaterial != NULL && !mpMaterial->IsUserAllocated()) {
        Layout::DeleteObj(mpMaterial);
        mpMaterial = NULL;
    }

    FreeStringBuffer();
}

ut::Color TextBox::GetVtxColor(u32 idx) const {
    return GetTextColor(idx / TEXTCOLOR_MAX);
}

void TextBox::SetVtxColor(u32 idx, ut::Color color) {
    SetTextColor(idx / TEXTCOLOR_MAX, color);
}

u8 TextBox::GetVtxColorElement(u32 idx) const {
    return reinterpret_cast<const u8*>(
        &mTextColors[idx / (4 * TEXTCOLOR_MAX)])[idx % 4];
}

void TextBox::SetVtxColorElement(u32 idx, u8 value) {
    reinterpret_cast<u8*>(&mTextColors[idx / (4 * TEXTCOLOR_MAX)])[idx % 4] =
        value;
}

void TextBox::DrawSelf(const DrawInfo& drawInfo) {
    if (!mTextBuf || !mpFont || !mpMaterial) {
        return;
    }

    LoadMtx(drawInfo);

    ut::WideTextWriter writer;
    ut::Rect textRect = GetTextDrawRect(&writer);

    ut::Color topCol =
        detail::MultipleAlpha(mTextColors[TEXTCOLOR_TOP], mGlbAlpha);
    ut::Color btmCol =
        detail::MultipleAlpha(mTextColors[TEXTCOLOR_BOTTOM], mGlbAlpha);

    writer.SetGradationMode(topCol != btmCol ? ut::CharWriter::GRADMODE_V
                                             : ut::CharWriter::GRADMODE_NONE);
    writer.SetTextColor(topCol, btmCol);

    ut::Color minCol = GetColor(mpMaterial->GetTevColor(TEVCOLOR_REG0));
    ut::Color maxCol = GetColor(mpMaterial->GetTevColor(TEVCOLOR_REG1));

    writer.SetColorMapping(minCol, maxCol);
    writer.SetupGX();

    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);

    const f32 hMag = GetTextAlignMag();
    const wchar_t* strPos = mTextBuf;
    const f32 textWidth = textRect.GetWidth();

    writer.SetCursor(textRect.left, -textRect.top);
    for (int remain = mTextLen; remain > 0;) {
        f32 lineWidth;
        bool bOver;
        const int lineStrNum = CalcLineStrNum(&lineWidth, &writer, strPos,
                                              remain, mSize.width, &bOver);

        const f32 textPosX = (textWidth - lineWidth) * hMag;
        writer.SetCursorX(textRect.left + textPosX);
        writer.PrintMutable(strPos, lineStrNum);
        if (bOver) {
            writer.PrintMutable(L"\n", 1);
        }
        strPos += lineStrNum;
        remain -= lineStrNum;
    }
}

u16 TextBox::GetStringBufferLength() const {
    if (mTextBufBytes == 0) {
        return 0;
    }

    return mTextBufBytes / sizeof(wchar_t) - 1;
}

void TextBox::AllocStringBuffer(u16 minLen) {
    if (minLen == 0) {
        return;
    }

    u32 allocLen = minLen;
    ++allocLen;

    const u32 textBufBytes = allocLen * sizeof(wchar_t);
    if (textBufBytes >= 0x10000) {
        NW4R_WARNING(FALSE, 646, "minLen is too large. - %d\n", minLen);
    }

    if (textBufBytes <= mTextBufBytes) {
        return;
    }

    FreeStringBuffer();

    mTextBuf = Layout::NewArray<wchar_t>(allocLen);
    if (mTextBuf) {
        mTextBufBytes = static_cast<u16>(textBufBytes);
    }
}

void TextBox::FreeStringBuffer() {
    if (mTextBuf) {
        Layout::DeletePrimArray(mTextBuf);
        mTextBuf = 0;
        mTextBufBytes = 0;
    }
}

u16 TextBox::SetString(const wchar_t* pStr, u16 pos) {
    return SetStringImpl(pStr, pos, std::wcslen(pStr));
}

u16 TextBox::SetString(const wchar_t* str, u16 dstIdx, u16 strLen) {
    return SetStringImpl(str, dstIdx, strLen);
}

u16 TextBox::SetStringImpl(const wchar_t* str, u16 dstIdx, u32 strLen) {
    if (mTextBuf == NULL) {
        NW4R_WARNING(FALSE, 737, "mTextBuf is NULL.\n");
        return NULL;
    }

    const u16 bufLen = GetStringBufferLength();
    if (dstIdx >= bufLen) {
        NW4R_WARNING(FALSE, 745, "dstIdx is out of range.\n");
        return 0;
    }

    u32 cpLen = bufLen;
    cpLen -= dstIdx;
    cpLen = ut::Min(strLen, cpLen);
    NW4R_WARNING(cpLen >= strLen, 753, "%d character(s) droped.\n",
                 strLen - cpLen);

    std::memcpy(mTextBuf + dstIdx, str, cpLen * sizeof(wchar_t));
    mTextLen = dstIdx + cpLen;
    mTextBuf[mTextLen] = NULL;

    return cpLen;
}

const ut::Font* TextBox::GetFont() const {
    return mpFont;
}

void TextBox::SetFont(const ut::Font* pFont) {
    if (mBits.bAllocFont) {
        NW4R_NULL_ASSERT(mpFont, 808);

        Layout::DeleteObj(const_cast<ut::Font*>(mpFont));
        mBits.bAllocFont = FALSE;
    }

    mpFont = pFont;

    if (mpFont) {
        SetFontSize(Size(static_cast<f32>(mpFont->GetWidth()),
                         static_cast<f32>(mpFont->GetHeight())));
    } else {
        SetFontSize(Size(0.0f, 0.0f));
    }
}

void TextBox::LoadMtx(const DrawInfo& drawInfo) {
    math::MTX34 mtx;

    if (drawInfo.IsMultipleViewMtxOnDraw()) {
        MTX34Mult(&mtx, &drawInfo.GetViewMtx(), &mGlbMtx);
    } else {
        MTX34Copy(&mtx, &mGlbMtx);
    }

    ReverseYAxis(&mtx);

    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

ut::Rect TextBox::GetTextDrawRect(ut::WideTextWriter* pWriter) const {
    ut::Rect textRect;

    pWriter->SetCursor(0.0f, 0.0f);

    pWriter->SetFont(*mpFont);
    pWriter->SetFontSize(mFontSize.width, mFontSize.height);

    pWriter->SetLineSpace(mLineSpace);
    pWriter->SetCharSpace(mCharSpace);

    if (mpTagProcessor) {
        pWriter->SetTagProcessor(mpTagProcessor);
    }

    CalcStringRect(&textRect, pWriter, mTextBuf, mTextLen, mSize.width);

    const Size textSize(textRect.GetWidth(), textRect.GetHeight());

    math::VEC2 ltPos = GetVtxPos();

    ltPos.x += (mSize.width - textSize.width) * GetTextMagH();
    ltPos.y -= (mSize.height - textSize.height) * GetTextMagV();

    textRect.left = ltPos.x;
    textRect.top = ltPos.y;
    textRect.right = ltPos.x + textSize.width;
    textRect.bottom = ltPos.y - textSize.height;

    return textRect;
}

f32 TextBox::GetTextMagH() const {
    switch (GetTextPositionH()) {
    case HORIZONTALPOSITION_LEFT:
    default:
        return 0.0f;
    case HORIZONTALPOSITION_CENTER:
        return 0.5f;
    case HORIZONTALPOSITION_RIGHT:
        return 1.0f;
    }
}

f32 TextBox::GetTextMagV() const {
    switch (GetTextPositionV()) {
    case VERTICALPOSITION_TOP:
    default:
        return 0.0f;
    case VERTICALPOSITION_CENTER:
        return 0.5f;
    case VERTICALPOSITION_BOTTOM:
        return 1.0f;
    }
}

u32 TextBox::MakeDrawFlag() const {
    u32 flag = 0;

    switch (GetTextPositionH()) {
    case HORIZONTALPOSITION_CENTER: {
        flag |= ut::WideTextWriter::DRAWFLAG_ALIGN_TEXT_CENTER;
        break;
    }

    case HORIZONTALPOSITION_RIGHT: {
        flag |= ut::WideTextWriter::DRAWFLAG_ALIGN_TEXT_RIGHT;
        break;
    }

    default: {
        break;
    }
    }

    return flag;
}

f32 TextBox::GetTextAlignMag() const {
    switch (GetTextAlignment()) {
    case TEXTALIGNMENT_DEFAULT:
    default:
        return GetTextMagH();
    case TEXTALIGNMENT_LEFT:
        return 0;
    case TEXTALIGNMENT_CENTER:
        return 0.5f;
    case TEXTALIGNMENT_RIGHT:
        return 1.0f;
    }
}

} // namespace lyt
} // namespace nw4r
