#ifndef KEY_TI_PC_KEYBOARD_H
#define KEY_TI_PC_KEYBOARD_H

#include <keyboard/tiKeyboard.h>
#include <keyboard/tiManager.h>

namespace textinput {

namespace keyboard {

namespace pctype {

struct PaneNameToControlKey {
    char szPaneName[20];
    VKeyCode eVKCode;
};

struct PaneNameToCharCodeWithModeAscii {
    const char* szPaneName; //!< at 0x0
    wchar_t wChar[4];       //!< at 0x4
};

struct PaneNameToCharCodeWithModeGrid {
    char szPaneName[17]; //!< at 0x0
    wchar_t wChar[4];    //!< at 0x14
};

struct CharCodeToAblaut {
    wchar_t wcCharCode;
    wchar_t wcAblaut[7];
};

struct VisiblePanes {
    u16 uNumVisiblePane;
    u16 uNumInvisiblePane;
    char* szVisiblePaneName[24];
    char* szInvisiblePaneName[24];
};

struct LanguageDependency {
    PaneNameToCharCodeWithModeAscii const* pPNToCCTableAscii; //!< at 0x0
    PaneNameToCharCodeWithModeGrid const* pPNToCCTableGrid;   //!< at 0x4
    PaneNameToControlKey const* pPNToCKTable;                 //!< at 0x8
    VisiblePanes const* pVisiblePlane;
    CharCodeToAblaut const* pCharCodeToAblaut;
};

class Base : public KeyboardBase {
public:
    enum InputMode {
        IM_DEFAULT,
        IM_CAPS,
        IM_SHIFT,
        IM_SHIFT_CAPS,
        IM_EURO,
        IM_NOTATION,
        IM_HIRAGANA,
        IM_KATAKANA,

        IM_MAX,
    };

    enum TranslateMode { TM_DIRECT, TM_HIRAGANA, TM_KATAKANA, TM_MAX };

public:
    struct State {
        bool outOfLength;                   //!< at 0x0
        u32 letterMode;                     //!< at 0x4
        LanguageDependency const* pLangDep; //!< at 0x8
    };

    class KeyState {
    public:
        enum {
            ABC_STAT_ASCII = 0,

            ABC_STAT_HIRAGANA = 1 << 0,
            ABC_STAT_KATAKANA = 1 << 1,

            ABC_STAT_MASK = (1 << 4) - 1,

            ABC_STAT_CAPS_LOCK = 1 << 6,
            ABC_STAT_SHIFT_KEY = 1 << 7,
        };

        enum {
            AIU_STAT_HIRAGANA = 0,
            AIU_STAT_KATAKANA = 1 << 0,

            AIU_STAT_MASK = ABC_STAT_MASK,

            AIU_STAT_DAKUTEN_FLAG = 1 << 5,
            AIU_STAT_HANDAKU_FLAG = 1 << 6,
            AIU_STAT_KOMOJI_FLAG = 1 << 7,
        };

        enum {
            MODE_ABC,
            MODE_AIU,
        };

    public:
        KeyState(Base* pParent)
            : mABCKeyState(ABC_STAT_ASCII),
              mMode(MODE_ABC),
              mAIUKeyState(AIU_STAT_HIRAGANA),
              mpLanguageDependency(NULL),
              mLanguage(US),
              mpParent(pParent) {}

        void init();

        bool allowDakuten() const {
            return (mAIUKeyState & AIU_STAT_DAKUTEN_FLAG) ? TRUE : FALSE;
        }
        bool allowHandaku() const {
            return (mAIUKeyState & AIU_STAT_HANDAKU_FLAG) ? TRUE : FALSE;
        }
        bool allowKomoji() const {
            return (mAIUKeyState & AIU_STAT_KOMOJI_FLAG) ? TRUE : FALSE;
        }

        bool isABC() const {
            return (mMode == MODE_ABC);
        }

        void setMode(u32 mode);

        u32 getABCState() const {
            return mABCKeyState & ABC_STAT_MASK;
        }
        u32 getABCFlag() const {
            return mABCKeyState & ~ABC_STAT_MASK;
        }
        u32 getAIUState() const {
            return mAIUKeyState & AIU_STAT_MASK;
        }
        u32 getAIUFlag() const {
            return mAIUKeyState & ~AIU_STAT_MASK;
        }

        void setABCState(u32 abcState);
        void setAIUState(u32 aiuState);
        void setABCFlag(u32 abcFlag);
        void setAIUFlag(u32 aiuFlag);
        void resetABCFlag(u32 abcFlag);

        void setLanguage(Language language) {
            mLanguage = language;
            this->refresh_();
        }

        TranslateMode getTranslateMode() const;
        InputMode getABCInputMode() const {
            return IM_DEFAULT;
        }
        InputMode getAIUInputMode() const;

        wchar_t getWCCode(char* pPaneName);
        wchar_t getWCCode(u32 index);
        VKeyCode getControlKey(char* pPaneName);

        void refreshText(nw4r::lyt::Pane* pRoot);

    private:
        void refresh_();

    private:
        u32 mABCKeyState;                               //!< at 0x0
        u32 mMode;                                      //!< at 0x4
        u32 mAIUKeyState;                               //!< at 0x8
        Language mLanguage;                             //!< at 0xC
        const LanguageDependency* mpLanguageDependency; //!< at 0x10
        Base* mpParent;                                 //!< at 0x14
    };

public:
    virtual void create(MEMAllocator* pAllocator);
    virtual void init();
    virtual void inputCharCode(wchar_t code);
    virtual void onKey(u32 event, void* pKeyData);

    virtual State& getState() {
        return mCurrentState;
    }

    virtual void setLanguage(Language language);

    virtual bool isShiftOn() const {
        return (mKeyState.getABCFlag() & KeyState::ABC_STAT_SHIFT_KEY) ? TRUE
                                                                       : FALSE;
    }
    virtual bool isCapsOn() const {
        return (mKeyState.getABCFlag() & KeyState::ABC_STAT_CAPS_LOCK) ? TRUE
                                                                       : FALSE;
    }

    virtual bool isABC() {
        return mKeyState.isABC();
    }
    virtual void setABC(bool abc);

    virtual InputMode getABCInputMode() const {
        return mKeyState.getABCInputMode();
    }
    virtual InputMode getAIUInputMode() const {
        return mKeyState.getAIUInputMode();
    }
    virtual TranslateMode getTranslateMode() const {
        return mKeyState.getTranslateMode();
    }
    virtual void setTranslateMode(TranslateMode translateMode);

    virtual void onlyQwerty(bool onlyQwerty);
    bool isOnlyQwerty() const {
        return mIsOnlyQwerty;
    }

    virtual void setLangKeyActive(bool active);
    bool isLangKeyActive() const {
        return mIsLangKeyActive;
    }

    virtual void setInputModeJP(bool, u32, u32) {}
    virtual void setInputModeCK(u32) {}

    virtual void refreshState() {}

    virtual void changeABCInputMode(InputMode mode);
    virtual void changeAIUInputMode(InputMode mode);

    virtual void updateFromReceiver(u32 command, void* pData);

    virtual void onActive();
    virtual void onClose();

protected:
    virtual wchar_t getWCCode(char* pPaneName);
    virtual VKeyCode getControlKey(char* pPaneName);

    virtual void sendInputWChar(wchar_t wc, bool se = FALSE);

    virtual void goSignInputMode() {}

    virtual void changePredictLanguage() {}

    virtual void updateFixMode();

    wchar_t getFocusedCode(wchar_t wc) const;

    Manager& mgr() {
        return *mpManager;
    }
    const Manager& mgr() const {
        return *mpManager;
    }

protected:
    State mCurrentState;       //!< at 0x14
    KeyState mKeyState;        //!< at 0x20
    MEMAllocator* mpAllocator; //!< at 0x38

private:
    bool mIsOnlyQwerty;    //!< at 0x3C
    bool mIsLangKeyActive; //!< at 0x3D
    Manager* mpManager;
};

class LayoutByNW4R;
class EventHandler : public nw4rmanager::TiEventHandler {
public:
    EventHandler(LayoutByNW4R* pLayoutByNW4R) : mpLayoutByNW4R(pLayoutByNW4R) {}
    virtual void onTiEvent(gui::PaneComponent* pPaneComponent, u32 event,
                           Input* pInput);

protected:
    LayoutByNW4R* mpLayoutByNW4R;
};

class UIObj : public gui::EventHandler {
public:
    class Listener {
    public:
        virtual void onEvent(UIObj* obj, u32 event, void* arg) = 0;
    };
};

class LayoutByNW4R : public Base,
                     public nw4rmanager::Layout,
                     public UIObj::Listener {
public:
    virtual ~LayoutByNW4R();
    virtual void create(MEMAllocator* pAllocator);
    virtual void init();
    virtual void draw();
    virtual void calc();

    virtual void inputCharCode(wchar_t code);
    virtual void onKey(u32 event, void* pKeyData);

    virtual void refreshState();

    virtual void setLanguage(Language lang);

    virtual void
    setPredictLanguageDialog(predictlang::LayoutByNW4R* pPredictLangDialog) {
        mpPredictLanguageDialog = pPredictLangDialog;
    }

    virtual void
    setSignWindow(keyboard::signwindow::LayoutByNW4R* pSignWindow) {
        mpSignWindow = pSignWindow;
    }

    virtual void setLineFeedButton(bool lineFeedButton);
    virtual void setPredictLanguageButton(bool predictLanguageButton);
    virtual void setSignWindowButton(bool signWindowButton);
    virtual void onlyQwerty(bool onlyQwerty);
    virtual void setLangKeyActive(bool active);

    bool isEnableLineFeedButton() const {
        return mLineFeedButton;
    }

    virtual void setInputModeJP(bool abc, u32 abcInputMode, u32 aiuInputMode);
    virtual void setInputModeCK(u32 abcInputMode) {
        this->setInputModeJP(TRUE, abcInputMode, NULL);
    }
    virtual void setTranslateMode(TranslateMode mode);

    virtual bool updateInput(int i, f32 x, f32 y, u32 trigFlag, u32 holdFlag,
                             u32 releaseFlag, void* pData);
    virtual bool updateInput(input::HKBManager& hkbManager);

    virtual void setABC(bool abc);

    virtual void updateFromReceiver(u32 command, void* pData);
    virtual void onActive();
    virtual void onClose();

protected:
    virtual void changeAnimationAllToNormal();

protected:
    EventHandler* mpEventHandler;
    predictlang::LayoutByNW4R* mpPredictLanguageDialog;
    keyboard::signwindow::LayoutByNW4R* mpSignWindow;
    bool mLineFeedButton;
};

class AnmPane : public nw4rmanager::AnmPane {
public:
    typedef enum {
        ANM_NORMAL,
        ANM_FOCUS_IN,
        ANM_FOCUS_OUT,
        ANM_ROLL_OVER,
        ANM_PUSHED,
        ANM_TOGGLE_ON,
        ANM_TOGGLE_OFF,
    } Animation;
};

} // namespace pctype

} // namespace keyboard

} // namespace textinput

#endif
