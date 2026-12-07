#ifndef KEY_TI_INPUTFORM_H
#define KEY_TI_INPUTFORM_H

#include <keyboard/tiAtokString.h>
#include <keyboard/tiCandidateBox.h>
#include <keyboard/tiHKBManager.h>
#include <keyboard/tiNw4rManager.h>
#include <keyboard/tiTextDrawer.h>
#include <keyboard/tiTextInputBase.h>
#include <keyboard/tiUtil.h>
#include <keyboard/tiZiString.h>

namespace textinput {
class Manager;

namespace inputform {

class EditBuffer {
public:
    EditBuffer()
        : mpString(NULL),
          mpUnfixString(NULL),
          mpZiString(NULL),
          mpAllocator(NULL) {}
    virtual ~EditBuffer();

    void create(MEMAllocator* pAllocator);

    tistring::Decolated* getString() {
        return mpString;
    }
    tistring::WithAtok* getUnfixString() {
        return mpUnfixString;
    }
    tistring::WithZi* getZiString() {
        return mpZiString;
    }

private:
    tistring::Decolated* mpString;
    tistring::WithAtok* mpUnfixString;
    tistring::WithZi* mpZiString;
    MEMAllocator* mpAllocator;
};

class DeadKeyStream {
public:
    DeadKeyStream();
    void Init();

    void PutFromSKB(Language lang, wchar_t cw);

    static wchar_t ToIndependentClass(wchar_t wc);

private:
    KPRQueue mKPRQUeue;
    static bool sbCompatibleFilterEnabled;
};

class Base : public CommandReceiver,
             public textdrawer::Base,
             public candidatebox::CandidateBoxCaller {
protected:
    class RowInfoManager {
    public:
        typedef struct Info_ {
            u16 back;
            u16 next;
            u16 strCount;
            u16 dispRowCount;
        } Info;

    public:
        RowInfoManager(u16 maxLength);
        ~RowInfoManager();

    private:
        Info* mpInfo;
        u16 mMaxLength;
        MEMAllocator* mpAllocator;
    };

public:
    typedef enum {
        IM_DIRECT,
        IM_ROMAJI,

        IM_MAX,
    } InputMode;

    typedef enum {
        PM_OFF,

        PM_ATOK,

        PM_US_EN,
        PM_US_FR,
        PM_US_SP,

        PM_EN,
        PM_DE,
        PM_FR,
        PM_SP,
        PM_IT,
        PM_NL,

        PM_CN,
        PM_KR,

        PM_MAX,
    } PredictMode;

    typedef enum {
        SF_NO_SCROLL,
        SF_SCROLL_ON,
        SF_SCROLL_BY_BACKSPACE,

        SF_MAX,
    } ScrollFlag;

public:
    Base(Manager* pManager);
    virtual ~Base();

    virtual void onCommand(INPUT_COMMAND eCommand, void* pData);

    virtual void init();
    virtual void create(MEMAllocator* pAllocator, EditBuffer* pBuffer);

    virtual void updateCandidateState_();

    virtual const wchar_t* getWCString() const {
        return mpString->getWCString();
    }

    virtual textinput::tistring::WithAtok* getAtokString() {
        return mpUnfixString;
    }

    virtual const wchar_t getCandidate() const {
        return mpString->getCandidate();
    }

    virtual u32 getCursorPos();

    virtual void setFont(const nw4r::ut::Font& rFont);

    virtual bool isEditMode();

    virtual bool checkHeadOfSentence(bool backCheck);

    virtual void setDestination(Destination dest);

    virtual void limitStringLength(u32 limitStringLength) {
        mLimitStringLength = limitStringLength;
    }

    virtual void limitRowNum(u32 limitRowNum) {
        mLimitRowNum = limitRowNum;
        if (1 == limitRowNum) {
            doWordWrap(FALSE);
        }
    }

    virtual void doWordWrap(bool doWordWrap) {
        mDoWordWrap = doWordWrap;
        restructRowInfo();
    }

    virtual void setLineDrawInfo(bool lineDraw, u32 lineCount) {
        mLineDraw = lineDraw;
        mSpecifyLineDrawCount = lineCount;
    }

    virtual void setLanguage(Language language);
    virtual void setPredictMode(PredictMode predictMode);
    virtual PredictMode getPredictMode();

    virtual u32 isOverRowLimit(u32 limitRowNum, const wchar_t* szString);
    virtual bool findURL(u32* pURLStart, u32* pURLEnd, const wchar_t* pStr,
                         u32 start, u32 end);

    virtual bool isInScroll() {
        return mScrollAnm.isActive();
    }

    virtual void
    setAtokDictionary(void* pAtokDictionary, int atokDictionarySize,
                      void* pApotDictionary, int apotDictionarySize,
                      void* pUserDictionary, int userDictionarySize);
    virtual void closeAtokDictionary();
    virtual bool isAtokDictionaryOpened() {
        return mpUnfixString->isDictionaryOpened();
    }

    virtual void enableSpaceByRight(bool rightWithSpace) {
        mRightWithSpace = rightWithSpace;
    }

    virtual void onClose();

    virtual bool canConvert() {
        return (this->getCurrentString() == mpUnfixString) ? TRUE : FALSE;
    }

protected:
    void restructRowInfo();
    tistring::Decolated* getCurrentString(bool turnOnPredict = FALSE);

private:
    virtual void create(MEMAllocator*) {}

protected:
    nw4r::ut::Rect mRect;
    Mtx mMtx;
    Destination mDestination;
    tistring::Decolated* mpString;
    tistring::WithAtok* mpUnfixString;
    tistring::WithZi* mpZiString;
    InputMode mInputMode;
    PredictMode mPredictMode;
    bool mPredictOn;
    bool mDoWordWrap;
    bool mRightWithSpace;
    f32 mCursorX;
    f32 mCursorY;
    f32 mScrollX;
    f32 mScrollY;
    util::Animation mScrollAnm;
    f32 mSustainTimer;
    ScrollFlag mScrollFlag;
    u32 mWordWrapCounter;
    u32 mLimitStringLength;
    u32 mLimitRowNum;
    GXColor mSelectedColor;
    f32 mfCursorTimer;
    u8 mGlobalAlpha;
    nw4r::ut::Color mCharColor;
    MEMAllocator* mpAllocator;

private:
    Manager* mpManager;
    DeadKeyStream mDKStream;
    Language mLanguage;
    bool mZiSelected;
    bool mCursorSelected;
    RowInfoManager mriManager;
    RowInfoManager::Info* mpCursorLine;
    RowInfoManager::Info* mpDrawEndLine;
    u16 mCursorLinePos;
    bool mLineDraw;
    u32 mSpecifyLineDrawCount;
    u32 muCursorTimer;
};

class LayoutByNW4R : public Base, public nw4rmanager::Layout {
public:
    LayoutByNW4R(Manager* pManager,
                 nw4r::lyt::MultiArcResourceAccessor* pMultiArcResourceAccessor,
                 const char* pszLayoutBinName, EventObserver* pEventObserver,
                 const char* pszFontName = NULL);

    virtual ~LayoutByNW4R();

    virtual void create(MEMAllocator* pAllocator, EditBuffer* pBuffer);
    virtual void init();
    virtual void draw();
    virtual void calc();
};

} // namespace inputform
} // namespace textinput

#endif
