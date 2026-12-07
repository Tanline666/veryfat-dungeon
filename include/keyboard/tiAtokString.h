#ifndef KEY_TI_ATOKSTRING_H
#define KEY_TI_ATOKSTRING_H

#include <keyboard/tiString.h>

#include <nw4r/ut.h>

namespace textinput {
namespace tistring {

/**
 * @~english @brief Dummy class. The ATOK library is unused in Wii Fit Plus.
 * @~japanese @brief ダミークラスです。Wii Fit Plus は ATOK
 * ライブラリを使いません。
 */
class WithAtok : public Decolated {
public:
    typedef struct {
        u8 PADDING[20];
    } DrawInfo;

public:
    virtual bool isFix() {
        return TRUE;
    }
    virtual void setFix(bool) {}

    virtual void initConverting() {}
    virtual bool isConverting() {
        return FALSE;
    }

    virtual const wchar_t* getConfirmedWCString() const {
        return NULL;
    }

    virtual void getCursorPos(u32*, u32*) {}

    virtual int getCurrentNumPredicted() {
        return NULL;
    }
    virtual void getPredicted(int, wchar_t[]) {}
    virtual void commitPredicted(int) {}

    virtual void pushBack(wchar_t) {}
    virtual void popBack() {}

    virtual void inputChar(wchar_t) {}
    virtual void backSpace() {}
    virtual void confirm(const wchar_t*) {}
    virtual bool moveCursorRight() {
        return FALSE;
    }
    virtual bool moveCursorLeft() {
        return FALSE;
    }

    virtual void setSelectedCandidate(s32) {}
    virtual bool isCandidateSelected() {
        return FALSE;
    }
    virtual s32 getSelectedCandidate() {
        return NULL;
    }

    virtual void init() {}
    virtual void setInputting(wchar_t) {}
    virtual void getDrawString(DrawInfo&) {}
    virtual void openDictionary(void*, int, void*, int, void*, int) {}
    virtual void closeDictionary() {}
    virtual bool hasConfirmedString() {
        return FALSE;
    }
    virtual void enableConfirmedString(bool) {}

    virtual void startConverting() {}
    virtual bool isDictionaryOpened() {
        return FALSE;
    }

    virtual void changeKanaMode(bool) {}
    bool getKanaMode() const {
        return FALSE;
    }

    /**
     * @~english @brief Dummy function.
     * @~japanese @brief ダミー関数。
     */
    virtual u16 getInputStringLength() {
        return NULL;
    }

    /**
     * @~english @brief Dummy function.
     * @~japanese @brief ダミー関数。
     */
    virtual void resetRelation() {}

    /**
     * @~english @brief Dummy function.
     * @~japanese @brief ダミー関数。
     */
    virtual void setFixMode(bool) {}
    bool getFixMode() const {
        return FALSE;
    }

    /**
     * @~english @brief Dummy function.
     * @~japanese @brief ダミー関数。
     */
    virtual void setFixPrediction(int, const char**) {}
    /**
     * @~english @brief Dummy function.
     * @~japanese @brief ダミー関数。
     */
    virtual void setDefaultPrediction(int, const char**) {}
};

} // namespace tistring
} // namespace textinput

#endif
