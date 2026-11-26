#ifndef NW4R_UT_NON_COPYABLE_H
#define NW4R_UT_NON_COPYABLE_H
#include <nw4r/types_nw4r.h>

namespace nw4r {
namespace ut {
namespace {

/**
 * @~english @brief Abstract class that prevents an inheriting class from being
 * copied.
 * @~japanese @brief 継承するクラスをコピーするのを拒む抽象クラス。
 */
class NonCopyable {
protected:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     */
    NonCopyable() {}
    /**
     * @~english @brief Destructor
     * @~japanese @brief デストラクタ
     */
    ~NonCopyable() {}

private:
    NonCopyable(const NonCopyable& /* rOther */);
    const NonCopyable& operator=(const NonCopyable&);
};

} // namespace
} // namespace ut
} // namespace nw4r

#endif
