#ifndef KEY_TI_NW4R_MANAGER_H
#define KEY_TI_NW4R_MANAGER_H

#include <keyboard/tiGUIManager.h>
#include <keyboard/tiHKBManager.h>
#include <keyboard/tiLayout.h>

#include <nw4r/lyt.h>

namespace textinput {

class EventObserver;

namespace nw4rmanager {

class AnmPane;
class Anim;

class AnmObserver {
public:
    typedef enum {
        EVENT_START,
        EVENT_END,

        EVENT_MAX,
    } AnmEvent;

    virtual void onChangeAnmState(AnmEvent eAnmEvent, AnmPane* pAnmPane,
                                  Anim* pAnm) = 0;
};

class AnmPane {
public:
    typedef enum {
        EVENT_TRIG,
        EVENT_POINTED,
        EVENT_RELEASE,
        EVENT_ANM_START,
        EVENT_ANM_END,
        EVENT_TOGGLE_OFF,
        EVENT_OPEN,
        EVENT_CLOSE,
        EVENT_PREV,
        EVENT_NEXT,
        EVENT_TRIG_TO_ON,
        EVENT_TRIG_TO_OFF,

        EVENT_MAX,
    } AnmPaneEvent;

public:
    AnmPane(nw4r::lyt::Pane* pPane, AnmObserver* pObserver = NULL);

    void destroy(MEMAllocator* pAllocator);

    virtual void init() {}
    virtual void calc();

    virtual void onAnmEvent(AnmPaneEvent) {}
    virtual void changeAnimation(u32 id);
    virtual bool isInAnimation() {
        if (mpCurrentAnim) {
            return TRUE;
        }

        return FALSE;
    }

protected:
    nw4r::lyt::Pane* mpPane;

private:
    nw4r::ut::List mAnms;
    Anim* mpCurrentAnim;
    AnmObserver* mpObserver;

public:
    nw4r::ut::Link mLink;
    nw4r::ut::Link mGroupLink;
};

class TiEventHandler : public gui::EventHandler {
public:
    typedef struct {
        s32 controllerID;
        f32 x;
        f32 y;
        u32 trig;
        u32 hold;
        u32 release;
    } Input;

public:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     */
    TiEventHandler() {}

    virtual void onEvent(gui::GUIComponent& rComponent, u32 event, void* pData);
    virtual void onTiEvent(gui::PaneComponent* pComponent, u32 event,
                           Input* pInput) = 0;

    virtual void setEventObserver(EventObserver* pEventObserver) {
        mpEventObserver = pEventObserver;
    }

protected:
    EventObserver* mpEventObserver; //!< // at 0x8
};

class PaneFifo {
public:
    PaneFifo() {
        this->init();
    }

    virtual void init() {
        for (int i = 0; i < mnFifoSize; ++i) {
            mpaFifo[i] = NULL;
        }
    }

    virtual void push(nw4r::lyt::Pane* pPane) {
        if (!mpaFifo[mnFifoSize - 1]) {
            for (int i = 0; i < mnFifoSize; ++i) {
                if (!mpaFifo[i]) {
                    mpaFifo[i] = pPane;
                    return;
                }
            }
        } else {
            for (int i = 1; i < mnFifoSize; ++i) {
                mpaFifo[i - 1] = mpaFifo[i];
                if (pPane == mpaFifo[i - 1]) {
                    mpaFifo[i - 1] = NULL;
                }
            }
            mpaFifo[mnFifoSize - 1] = pPane;
        }
    }

private:
    const static int mnFifoSize = 5;
    nw4r::lyt::Pane* mpaFifo[mnFifoSize];
};

class Layout {
public:
    Layout(nw4r::lyt::MultiArcResourceAccessor* pMultiArcResourceAccessor,
           const char* pszLayoutBinName, EventObserver* pEventObserver);
    virtual ~Layout();

    virtual void createWithEventHandler(MEMAllocator* pAllocator,
                                        TiEventHandler* pEventHandler);

    virtual void init();
    virtual void initPaneManager();
    virtual void draw();
    virtual void calc();

    virtual bool updateInput(int i, f32 x, f32 y, u32 trigFlag, u32 holdFlag,
                             u32 releaseFlag, void* pData);
    virtual bool updateInput(input::HKBManager& hkbManager);

    virtual TiLayout* getLayout() {
        return mpLayout;
    }

    virtual nw4r::lyt::Pane* getPane(const char* szPaneName);
    virtual const nw4r::lyt::Pane* getPane(const char* szPaneName) const;

    virtual u32 getFlightDuration(int i, const char* szPaneName);

    virtual void setAnimOn(bool bAnimOn) {
        mAnimOn = bAnimOn;
    }

    virtual void drawPane(const char* pPaneName);

    virtual void setRootPaneScaleFor16x9();
    virtual void setRootPaneScaleFor4x3();

    virtual void setProjectionMtx();

    virtual void setPaneLastDrawReceived(nw4r::lyt::Pane* pLastDrawPane) {
        mAnmPaneFifo.push(pLastDrawPane);
    }
    virtual void initPaneLastDrawReceived() {
        mAnmPaneFifo.init();
    }

    virtual void setVisible(const char* pPaneName, bool visible);
    virtual bool isVisible(const char* pPaneName, bool* pResult) const;

    virtual void setString(const char* pPaneName, const wchar_t* sz);
    virtual nw4rmanager::AnmPane* searchAnmPane(const char* szPaneName);
    virtual nw4rmanager::AnmPane* searchAnmPane(wchar_t code);

    void removeAnmPane(textinput::nw4rmanager::AnmPane* pAnmPane) {
        nw4r::ut::List_Remove(&mAnmPanes, pAnmPane);
    }

    textinput::nw4rmanager::AnmPane*
    getNextAnmPane(textinput::nw4rmanager::AnmPane* pAnmPane) {
        return static_cast<textinput::nw4rmanager::AnmPane*>(
            nw4r::ut::List_GetNext(&mAnmPanes, pAnmPane));
    }
    const textinput::nw4rmanager::AnmPane*
    getNextAnmPane(const textinput::nw4rmanager::AnmPane* pAnmPane) const {
        return static_cast<const textinput::nw4rmanager::AnmPane*>(
            nw4r::ut::List_GetNext(&mAnmPanes, pAnmPane));
    }

    textinput::nw4rmanager::AnmPane* getFirstAnmPane() {
        return this->getNextAnmPane(NULL);
    }
    const textinput::nw4rmanager::AnmPane* getFirstAnmPane() const {
        return this->getNextAnmPane(NULL);
    }

protected:
    TiLayout* mpLayout;
    const char* mpszLayoutBinName;
    nw4r::lyt::MultiArcResourceAccessor* mpMultiArcResourceAccessor;
    gui::PaneManager* mpPaneManager;
    EventObserver* mpEventObserver;
    nw4r::lyt::DrawInfo mDrawInfo;
    nw4r::ut::List mAnmPanes;
    nw4r::ut::Rect mScreenRect;
    bool mAnimOn;
    bool mAspectRatio4x3;
    PaneFifo mAnmPaneFifo;
};

} // namespace nw4rmanager
} // namespace textinput

#endif
