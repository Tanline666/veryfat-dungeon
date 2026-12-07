#ifndef KEY_TI_TOOLBAR_H
#define KEY_TI_TOOLBAR_H

#include <keyboard/tiHKBManager.h>
#include <keyboard/tiKeyboard.h>
#include <keyboard/tiNw4rManager.h>

namespace textinput {
class EventObserver;
class Manager;

namespace toolbar {

class Base {
public:
    Base(Manager* pManager)
        : mpManager(pManager),
          mQwerty(TRUE),
          mLanguage(US),
          mpAllocator(NULL) {}

    virtual void create(MEMAllocator* pAllocator) {
        mpAllocator = pAllocator;
    }
    virtual void init() {}

    virtual bool isQwerty() const {
        return mQwerty;
    }

protected:
    bool mQwerty;
    Language mLanguage;
    MEMAllocator* mpAllocator;

private:
    Manager* mpManager;
};

class LayoutByNW4R : public Base, nw4rmanager::Layout {
public:
};

} // namespace toolbar
} // namespace textinput

#endif
