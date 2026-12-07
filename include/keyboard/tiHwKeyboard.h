#ifndef KEY_TI_HW_KEYBOARD_H
#define KEY_TI_HW_KEYBOARD_H

#include <keyboard/tiHKBManager.h>
#include <keyboard/tiTextInputBase.h>

namespace textinput {
class Manager;

namespace keyboard {
namespace hwkey {

class HWKeyboard : public CommandSender {
public:
    HWKeyboard(Manager* pManager);
    virtual bool updateInput(input::HKBManager& rHkbManager);

    virtual void init();
    wchar_t convertWCCode(wchar_t wc) const;
};

} // namespace hwkey
} // namespace keyboard
} // namespace textinput

#endif
