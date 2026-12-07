#ifndef KEY_TI_ZISTRING_H
#define KEY_TI_ZISTRING_H

#include <keyboard/tiString.h>

namespace textinput {
namespace tistring {

class WithZi : public Decolated {
public:
    virtual void init() {}

    virtual void pushBack(wchar_t) {}
    virtual void popBack() {}

    virtual void inputChar(wchar_t) {}
    virtual void setInputting(wchar_t) {}

    virtual void backSpace() {}
    virtual void confirm(const wchar_t*) {}
};

} // namespace tistring
} // namespace textinput

#endif
