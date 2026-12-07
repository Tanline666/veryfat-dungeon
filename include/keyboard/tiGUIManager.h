#ifndef KEY_TI_GUI_MANAGER_H
#define KEY_TI_GUI_MANAGER_H

#include <types.h>

#include <nw4r/lyt.h>

#include <revolution/KPAD.h>
#include <revolution/MTX.h>

#define GUI_NUMPOINT 8

namespace textinput {
namespace gui {

class GUIInterface {
public:
    virtual ~GUIInterface() {}

    virtual void create() {}
    virtual void init() {}
    virtual void calc() {}
    virtual void draw(Mtx&) {}
    virtual void draw() {}
};

class GUIComponent;

class EventHandler {
public:
    typedef enum {
        EVENT_POINT_IN,
        EVENT_POINT_OUT,
        EVENT_MOVE,
        EVENT_DRAG,
        EVENT_TRIG,
        EVENT_RELEASE,

        EVENT_MAX,
    } EventType;

public:
    EventHandler() : mLatestEventCtrlNo(NULL) {}
    virtual ~EventHandler() {}

    virtual void onEvent(GUIComponent&, u32, void*) {}

    virtual void setLatestEventCtrlNo(int latestEventCtrlNo) {
        mLatestEventCtrlNo = latestEventCtrlNo;
    }
    virtual int getLatestEventCtrlNo() {
        return mLatestEventCtrlNo;
    }

private:
    int mLatestEventCtrlNo; //!< // at 0x4
};

class GUIManager;

class GUIComponent : public GUIInterface {
public:
    GUIComponent(u32 id)
        : mID(id),
          mDragButtonMask(0xFFFF),
          mpManager(NULL),
          mTriggerTarget(FALSE),
          mpListener(NULL),
          mInitialized(FALSE) {
        init();
    }

    virtual void init() {
        if (mInitialized) {
            return;
        }

        for (int i = 0; i < GUI_NUMPOINT; ++i) {
            mPointing[i] = FALSE;
            mDragStartPos[i].x = NULL;
            mDragStartPos[i].y = NULL;
            mDragStartPos[i].z = NULL;
            mDragging[i] = FALSE;
            mCursorMoveDuration[i] = NULL;
        }
    }

private:
    bool mInitialized;
    bool mPointing[GUI_NUMPOINT];
    bool mDragging[GUI_NUMPOINT];
    Vec mDragStartPos[GUI_NUMPOINT];
    u32 mDragButtonMask;

    u32 mID;

    u16 mCursorMoveDuration[GUI_NUMPOINT];
    bool mTriggerTarget;

    GUIManager* mpManager;
    EventHandler* mpListener;

private:
    void onEvent(u32 event, void* pData) {
        if (mpListener) {
            mpListener->onEvent(*this, event, pData);
        }
    }

    friend class GUIManager;
};

class GUIManager : public GUIInterface {
private:
    class IDToComponent {
    public:
        IDToComponent(u32 id, GUIComponent* pComponent)
            : mID(id), mpComponent(pComponent) {}

        u32 getID() const {
            return mID;
        }
        GUIComponent* getComponent() {
            return mpComponent;
        }
        const GUIComponent* getComponent() const {
            return mpComponent;
        }

    private:
        u32 mID;
        GUIComponent* mpComponent;

    public:
        nw4r::ut::Link mLink;
    };

public:
    virtual ~GUIManager();
    virtual void init();

    virtual void addComponent(GUIComponent* pComponent);

    virtual GUIComponent* getComponent(u32 id);
    virtual const GUIComponent* getComponent(u32 id) const;

    virtual bool update(int, const KPADStatus*, f32, f32, void*) {
        return FALSE;
    }
    virtual bool update(int i, f32 x, f32 y, u32 trigFlag, u32 holdFlag,
                        u32 releaseFlag, void* pData);

    virtual void draw();
    virtual void calc();

    virtual void onEvent(GUIComponent& rComponent, u32 event, int ctrlNo,
                         void* pData) {
        if (mpEventHandler) {
            mpEventHandler->setLatestEventCtrlNo(ctrlNo);
            mpEventHandler->onEvent(rComponent, event, pData);
        }
        rComponent.onEvent(event, pData);
    }

    virtual void setAllComponentTriggerTarget(bool b);

    virtual void setEventHandler(EventHandler* pEventHandler) {
        mpEventHandler = pEventHandler;
    }

    virtual EventHandler* changeEventHandler(EventHandler* pEventHandler) {
        EventHandler* pOldEventHandler = mpEventHandler;
        mpEventHandler = pEventHandler;
        return pOldEventHandler;
    }

    virtual void setDraggingButton(u32 draggingButton);

protected:
    EventHandler* mpEventHandler;
    MEMAllocator* mpAllocator;

private:
    nw4r::ut::List mIDToComponent;
};

class PaneComponent;
class PaneManager : public GUIManager {
private:
    class PaneToComponent {
    public:
        PaneToComponent(nw4r::lyt::Pane* pPane, PaneComponent* pComponent)
            : mpPane(pPane), mpComponent(pComponent) {}

        nw4r::lyt::Pane* getPane() {
            return mpPane;
        }
        const nw4r::lyt::Pane* getPane() const {
            return mpPane;
        }
        PaneComponent* getComponent() {
            return mpComponent;
        }
        const PaneComponent* getComponent() const {
            return mpComponent;
        }

    private:
        nw4r::lyt::Pane* mpPane;
        PaneComponent* mpComponent;

    public:
        nw4r::ut::Link mLink;
    };

public:
    virtual ~PaneManager();

    virtual void createLayoutScene(const nw4r::lyt::Layout& rLayout);

    virtual PaneComponent* getPaneComponentByPane(nw4r::lyt::Pane*);

    PaneComponent* searchPaneComponent(const char* pName);

private:
    void walkInChildren(nw4r::lyt::PaneList& rPaneList);
    void addPane_(nw4r::lyt::Pane* pPane);

protected:
    const nw4r::lyt::DrawInfo* mpDrawInfo;
    u16 mNumPoint;

private:
    u32 mIDCounter;
    nw4r::ut::List mPaneToComponent;
};

class PaneComponent : public GUIComponent {
public:
    PaneComponent(u32 id) : GUIComponent(id), mpPane(NULL) {}

    virtual void setPane(nw4r::lyt::Pane* pPane) {
        mpPane = pPane;
    }
    nw4r::lyt::Pane* getPane() {
        return mpPane;
    }

    virtual bool contain(f32 x, f32 y);
    virtual void draw();
    virtual bool isVisible();

private:
    nw4r::lyt::Pane* mpPane;
};

} // namespace gui
} // namespace textinput

#endif
