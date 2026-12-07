#ifndef KEY_TI_LAYOUT_GATHER_H
#define KEY_TI_LAYOUT_GATHER_H

#include <types.h>

namespace textinput {

class LayoutGather {
public:
    class Singleton {
    public:
        Singleton() {}
        ~Singleton() {}
        static LayoutGather* getInstance() {
            static LayoutGather sGather;
            return &sGather;
        }
    };

    friend class Singleton;

protected:
    LayoutGather();
    ~LayoutGather();

public:
    void changeCapsLock(const bool& capsLock);
    bool isCapsLock() const {
        return mCapsLock;
    }
    void setCapsLock(const bool& capsLock) {
        mCapsLock = capsLock;
    }

    bool isHWPressedShift() const {
        return mPressedShift;
    }

    bool isPressedShiftB() const {
        return mPressedShiftB;
    }

    bool isHoldingShift() const {
        return this->isHWPressedShift() || this->isPressedShiftB();
    }

private:
    struct {
        bool mCapsLock : 1;
        bool mPressedShift : 1;
        bool mPressedShiftB : 1;
        u8 : 0;
    };
};

} // namespace textinput

#endif
