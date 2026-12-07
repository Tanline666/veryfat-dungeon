#include <MSL/wchar.h>
#include <keyboard/tiUtil.h>

namespace textinput {
namespace util {

extern const wchar_t* s_alphabet_map[];

wchar_t toWLower(wchar_t wc) {
    wchar_t* pFound = wcschr((wchar_t*)s_alphabet_map[1], wc);
    if (pFound) {
        int offset = pFound - s_alphabet_map[1];
        return s_alphabet_map[0][offset];
    }

    return wc;
}

wchar_t toWUpper(wchar_t wc) {
    wchar_t* pFound = wcschr((wchar_t*)s_alphabet_map[0], wc);
    if (pFound) {
        int offset = pFound - s_alphabet_map[0];
        return s_alphabet_map[1][offset];
    }

    return wc;
}

wchar_t reverseLetterCaseW(wchar_t wc) {
    if (L'a' <= wc && wc <= L'z') {
        return toWUpper(wc);
    }

    if (L'A' <= wc && wc <= L'Z') {
        return toWLower(wc);
    }

    return wc;
}

} // namespace util
} // namespace textinput
