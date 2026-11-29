#ifndef RP_KERNEL_SYSTEM_WINDOW_MGR_H
#define RP_KERNEL_SYSTEM_WINDOW_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSingleton.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysMessage;

/**
 * @~english @brief System window manager
 */
class RPSysSystemWinMgr {
    RP_SINGLETON_DECL(RPSysSystemWinMgr);

public:
    enum E_ALIGN {};

    enum E_BUTTON {
        E_BUTTON_YES,
        E_BUTTON_NO,
    };

    enum E_WINDOW_TYPE {
        E_WINDOW_TYPE_TEXT,
        E_WINDOW_TYPE_ERROR,
    };

    enum E_RESULT {
        RESULT_NONE,
        RESULT_WAIT,
        RESULT_YES,
        RESULT_NO,
        RESULT_4,
        RESULT_5,
        RESULT_CONTINUE,
    };

    enum ESound {};

public:
    void setSystemWindow(E_WINDOW_TYPE type, u32 group, RPSysMessage* pMessage,
                         int argc, ...);

    void setCursors();
    /**
        void setDefaultCursor(E_BUTTON button) {
            unkAF = 0;
            unkB0 = button;
            unkAB = 0;
            unkAC = 0;
            unkAD = 0;
            unkAE = 0;
        }
            */

    E_RESULT getResult() {
        return mResult;
    }

private:
    u32 unk4;
    RPSysLayout* mLayout; //!< at 0x8
    char unkC[76];
    RPSysLytAnmObj* mLytAnmObj; //!< at 0x58
    u8 unk5C[128];

    E_RESULT mResult; // keeping here just in case.
};

//! @}

#endif
