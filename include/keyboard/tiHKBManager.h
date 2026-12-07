#ifndef KEY_TI_HKB_MANAGER
#define KEY_TI_HKB_MANAGER

#include <types.h>

namespace textinput {
namespace input {
class KBDListener {
public:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     */
    KBDListener() : mpPrevListener(NULL), mpNextListener(NULL) {}
    virtual ~KBDListener() {}

private:
    KBDListener* mpPrevListener;
    KBDListener* mpNextListener;
};

class HKBManager {
public:
    static HKBManager& GetInstance() {
        return sInstance;
    }

    void Initialize();
    void Terminate();
    void Update();

private:
    static HKBManager sInstance;
};
} // namespace input
} // namespace textinput

#endif
