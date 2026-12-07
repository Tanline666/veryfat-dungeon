#ifndef KEY_TI_MANAGER_H
#define KEY_TI_MANAGER_H
#include <keyboard/tiHwKeyboard.h>
#include <keyboard/tiInputForm.h>
#include <keyboard/tiTextInputBase.h>

#include <nw4r/lyt.h>

namespace textinput {
namespace keyboard {

namespace hwkey {
class HWKeyboard;
} // namespace hwkey

namespace pctype {
class LayoutByNW4R;
} // namespace pctype

namespace cellphonetype {
class LayoutByNW4R;
} // namespace cellphonetype

namespace signwindow {
class LayoutByNW4R;
} // namespace signwindow

} // namespace keyboard

namespace candidatebox {
class LayoutByNW4R;
} // namespace candidatebox

namespace toolbar {
class LayoutByNW4R;
} // namespace toolbar

namespace predictlang {
class LayoutByNW4R;
} // namespace predictlang

class EventObserver {
public:
    virtual void onInput(textinput::CommandReceiver::INPUT_COMMAND, void*) {}
};

class Manager : public Base {
public:
    Manager(MEMAllocator* pAllocator,
            nw4r::lyt::MultiArcResourceAccessor* pMultiArcResourceAccessor,
            EventObserver* pEventObserver = NULL);
    virtual ~Manager();

    virtual void create(MEMAllocator* pAllocator = NULL);
    virtual void init();
    virtual void calc();
    virtual void draw();

    virtual bool updateInput(int i, f32 x, f32 y, u32 trigFlag, u32 holdFlag,
                             u32 releaseFlag);
    virtual bool updateInput(input::HKBManager& hkbManager);

    virtual void SetFont(nw4r::lyt::FontRefLink* pFontLink);

    virtual const wchar_t* getWCString() const;
    virtual void setWCString(const wchar_t* szString);

    virtual void setLanguage(Language language);
    virtual Language getLanguage() const {
        return mLanguage;
    }

    virtual void setDestination(textinput::Destination dst);

    virtual void limitStringLength(u32 length);
    virtual void limitRowNum(u32 num);

    virtual void setAnimationOn(bool on);
    virtual void setAspectRatio(bool is4x3);

    virtual void setSecretInputMode(bool on) {
        mpInputForm->setSecretModeOn(on);
    }

    /**
     * @~english @brief Dummy function.
     * @~japanese @brief ダミー関数。
     *
     * @~english @param num Dummy argument
     * @~japanese @param num ダミー引数
     * @~english @param szPredicts Dummy argument
     * @~japanese @param szPredicts ダミー引数
     */
    virtual void setDefaultPredictionJP(int num, const char* szPredicts[61]) {
        getInputForm()->getAtokString()->setDefaultPrediction(num, szPredicts);
    }
    /**
     * @~english @brief Dummy function.
     * @~japanese @brief ダミー関数。
     *
     * @~english @param num Dummy argument
     * @~japanese @param num ダミー引数
     * @~english @param szPredicts Dummy argument
     * @~japanese @param szPredicts ダミー引数
     */
    virtual void setFixedPredictionJP(int num, const char* szPredicts[61]) {
        getInputForm()->getAtokString()->setFixPrediction(num, szPredicts);
    }

    virtual void setTitleText(wchar_t* szString);

    virtual void start() {}
    virtual void end() {}

    virtual inputform::LayoutByNW4R* getInputForm() {
        return mpInputForm;
    }
    virtual const inputform::LayoutByNW4R* getInputForm() const {
        return mpInputForm;
    }

    virtual keyboard::hwkey::HWKeyboard* getHWKeyboard() {
        return mpHWKeyboard;
    }
    virtual const keyboard::hwkey::HWKeyboard* getHWKeyboard() const {
        return mpHWKeyboard;
    }

    virtual keyboard::pctype::LayoutByNW4R* getPCKeyboard() {
        return mpPCKeyboard;
    }
    virtual const keyboard::pctype::LayoutByNW4R* getPCKeyboard() const {
        return mpPCKeyboard;
    }

    virtual keyboard::cellphonetype::LayoutByNW4R* getCellPhoneKeyboard() {
        return mpCellPhoneKeyboard;
    }
    virtual const keyboard::cellphonetype::LayoutByNW4R*
    getCellPhoneKeyboard() const {
        return mpCellPhoneKeyboard;
    }

    virtual keyboard::signwindow::LayoutByNW4R* getSignKeyboard() {
        return mpSignWindow;
    }
    virtual const keyboard::signwindow::LayoutByNW4R* getSignKeyboard() const {
        return mpSignWindow;
    }

    virtual candidatebox::LayoutByNW4R* getCandidateBox() {
        return mpCandidateBox;
    }
    virtual const candidatebox::LayoutByNW4R* getCandidateBox() const {
        return mpCandidateBox;
    }

    virtual toolbar::LayoutByNW4R* getToolBar() {
        return mpToolBar;
    }
    virtual const toolbar::LayoutByNW4R* getToolBar() const {
        return mpToolBar;
    }

protected:
    MEMAllocator* mpAllocator;
    nw4r::lyt::MultiArcResourceAccessor* mpMultiArcResourceAccessor;
    inputform::EditBuffer* mpEditBuffer;
    keyboard::hwkey::HWKeyboard* mpHWKeyboard;

    keyboard::pctype::LayoutByNW4R* mpPCKeyboard;
    keyboard::cellphonetype::LayoutByNW4R* mpCellPhoneKeyboard;
    inputform::LayoutByNW4R* mpInputForm;
    candidatebox::LayoutByNW4R* mpCandidateBox;
    toolbar::LayoutByNW4R* mpToolBar;
    predictlang::LayoutByNW4R* mpPredictLanguageDialog;
    keyboard::signwindow::LayoutByNW4R* mpSignWindow;

    EventObserver* mpEventObserver;

    Destination mDestination;
    Language mLanguage;
    bool mAspectRatio4x3;
};

} // namespace textinput

#endif
