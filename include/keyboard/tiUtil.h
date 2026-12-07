#ifndef KEY_TI_UTIL_H
#define KEY_TI_UTIL_H

#include <types.h>

namespace textinput {
namespace util {
extern wchar_t reverseLetterCaseW(wchar_t wc);

extern wchar_t KBD_ConvertDakuten(wchar_t c);
extern wchar_t KBD_ConvertHandaku(wchar_t c);
extern wchar_t KBD_ConvertSmall(wchar_t c);

extern void replaceChar(char* szDst, size_t length, const char* szSrc, int at,
                        char c);

extern bool strcmp(const char* a, const char* b);

class AnimObserver {
public:
    typedef enum {
        AE_START,
        AE_END,

        AE_MAX,
    } AnmEvent;

public:
    virtual void onAnmEvent(AnmEvent anmEvent, void* pData) = 0;
};

class Animation {
public:
    Animation()
        : mAnimationTime(NULL),
          mInAnimation(FALSE),
          mSE(FALSE),
          mpAnimObserver(NULL) {}

    virtual void startAnm(f32 start, f32 end, f32 animationTime = 15.0f,
                          AnimObserver* pAnimObserver = NULL,
                          void* pData = NULL) {
        mStartPoint = start;
        mEndPoint = end;
        mAnimationTime = animationTime;
        mCurrentFrame = 0;
        mInAnimation = TRUE;
        mpAnimObserver = pAnimObserver;
        mpData = pData;
        mSE = FALSE;

        if (mpAnimObserver) {
            mpAnimObserver->onAnmEvent(AnimObserver::AE_START, mpData);
        }
    }

    virtual void calc() {
        if (!mInAnimation) {
            return;
        }

        if (mCurrentFrame < mAnimationTime) {
            mCurrentFrame = mCurrentFrame + 1.0f;
        } else {
            if (mInAnimation && mpAnimObserver) {
                mpAnimObserver->onAnmEvent(AnimObserver::AE_END, mpData);
            }

            mInAnimation = FALSE;
        }
    }

    virtual f32 getValue();

    virtual bool isActive() {
        return mInAnimation;
    }

protected:
    f32 mStartPoint;
    f32 mEndPoint;
    f32 mCurrentFrame;
    f32 mAnimationTime;
    bool mInAnimation;
    bool mSE;
    AnimObserver* mpAnimObserver;
    void* mpData;
};
} // namespace util
} // namespace textinput

#endif
