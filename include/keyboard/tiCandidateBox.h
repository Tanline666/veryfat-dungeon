#ifndef KEY_TI_CANDIDATE_BOX_H
#define KEY_TI_CANDIDATE_BOX_H

#include <keyboard/tiNw4rManager.h>
#include <keyboard/tiTextInputBase.h>


namespace textinput {
class Manager;
namespace candidatebox {

class Base;

class CandidateBoxCaller {
public:
    CandidateBoxCaller() : mpCandidateBox(NULL) {}
    virtual void resetCandidate();

protected:
    candidatebox::Base* mpCandidateBox; //!< // at 0x4
};

class Base : public CommandSender {
public:
    class Candidates {
    public:
        Candidates() : mNumCandidate(NULL) {}

    private:
        s32 mNumCandidate;
        wchar_t mSzwcPredicted[20][16];
    };

    virtual ~Base();

    virtual void setCommandReceiver(CommandReceiver* pCommandReceiver);

    bool checkValidation();

protected:
    Candidates* mpCandidates;  //!< // at 0x10
    MEMAllocator* mpAllocator; //!< // at 0x14
    bool mOn;                  //!< // at 0x18
    bool mInvalid;             //!< // at 0x19
    Language mLanguage;        //!< // at 0x1C

private:
    Manager* mpManager; //!< // at 0x20
};

class LayoutByNW4R : public Base, public nw4rmanager::Layout {};

} // namespace candidatebox
} // namespace textinput

#endif
