#ifndef KEY_TI_STRING_H
#define KEY_TI_STRING_H

#include <revolution/KPR.h>
#include <revolution/MEM.h>

namespace textinput {
namespace tistring {

class StringBase {
public:
    StringBase(u16 maxLength = 1024)
        : mLength(NULL),
          mMaxLength(maxLength),
          mpszString(NULL),
          mpszTmpString(NULL),
          mwcCandidate(NULL),
          mpAllocator(NULL) {}
    virtual ~StringBase();

    virtual void create(MEMAllocator* pAllocator);

    virtual void pushBack(wchar_t cw);
    virtual void popBack();

    virtual void clear();

    virtual const u16 getLength() const {
        return mLength;
    }

    virtual bool append(const wchar_t* sz);
    virtual bool insert(u16 pos, const wchar_t* sz);
    virtual void remove(u16 pos, u16 len = 1);
    virtual void replace(u16 pos, u16 len, const wchar_t* sz);

    virtual void set(const wchar_t* sz);
    virtual void setAt(u16 at, wchar_t wc);
    virtual void setLength(u16 pos);

    virtual const wchar_t* getWCString() const {
        return mpszString;
    }

    virtual void setCandidate(wchar_t wcChar) {
        mwcCandidate = wcChar;
    }
    virtual const wchar_t getCandidate() const {
        return mwcCandidate;
    }

protected:
    u16 mMaxLength;            //!< // at 0x4
    u16 mLength;               //!< // at 0x6
    wchar_t* mpszString;       //!< // at 0x8
    wchar_t* mpszTmpString;    //!< // at 0xC
    wchar_t mwcCandidate;      //!< // at 0x10
    MEMAllocator* mpAllocator; //!< // at 0x14
};

class KanaStream {
public:
    KanaStream() {}

    void Init();
    u32 Put(wchar_t cw) {
        return KPRPutChar(&mKPRQueue, cw);
    }

private:
    KPRQueue mKPRQueue;
};

class Decolated : public StringBase {
public:
    typedef enum {
        TM_DIRECT,
        TM_HIRAGANA,
        TM_KATAKANA,
        TM_HANGUL,

        TM_MAX,
    } TranslateMode;

protected:
    u32 mCursorPos;               //!< // at 0x18
    u32 mSustainFrom;             //!< // at 0x1C
    bool mSustain;                //!< // at 0x20
    TranslateMode mTranslateMode; //!< // at 0x24
    KanaStream mKanaStream;       //!< // at 0x28
};

} // namespace tistring
} // namespace textinput

#endif
