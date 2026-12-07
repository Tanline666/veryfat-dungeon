#include <keyboard/tiInputForm.h>
#include <keyboard/tiLayoutGather.h>
#include <keyboard/tiPcKeyboard.h>
#include <keyboard/tiToolBar.h>
#include <keyboard/tiUtil.h>

namespace textinput {
namespace keyboard {
namespace pctype {

const static PaneNameToCharCodeWithModeGrid csGridKeyboard[56] = {
    {"P_Gkey_00", 0x00e0, 0x0021, 0x0000, 0x0000}, // Row 1
    {"P_Gkey_01", 0x00e1, 0x003f, L'あ', L'ア'},   // Row 1
    {"P_Gkey_02", 0x00e2, 0x0026, L'か', L'カ'},   // Row 1
    {"P_Gkey_03", 0x00e4, 0x2033, L'さ', L'サ'},   // Row 1
    {"P_Gkey_04", 0x00e8, 0x0027, L'た', L'タ'},   // Row 1
    {"P_Gkey_05", 0x00e9, 0xff5e, L'な', L'ナ'},   // Row 1
    {"P_Gkey_06", 0x00ea, 0x003a, L'は', L'ハ'},   // Row 1
    {"P_Gkey_07", 0x00eb, 0x003b, L'ま', L'マ'},   // Row 1
    {"P_Gkey_08", 0x00ec, 0x0040, L'や', L'ヤ'},   // Row 1
    {"P_Gkey_09", 0x00ed, 0x007e, L'ら', L'ラ'},   // Row 1
    {"P_Gkey_10", 0x00ee, 0x005f, L'わ', L'ワ'},   // Row 1

    {"P_Gkey_11", 0x00e0, 0x002b, 0x0000, 0x0000}, // Row 2
    {"P_Gkey_12", 0x00e1, 0x002d, L'い', L'イ'},   // Row 2
    {"P_Gkey_13", 0x00e2, 0x002a, L'き', L'キ'},   // Row 2
    {"P_Gkey_14", 0x00e4, 0x002f, L'し', L'シ'},   // Row 2
    {"P_Gkey_15", 0x00e8, 0x00d7, L'ち', L'チ'},   // Row 2
    {"P_Gkey_16", 0x00e9, 0x00f7, L'に', L'ニ'},   // Row 2
    {"P_Gkey_17", 0x00ea, 0x003d, L'ひ', L'ヒ'},   // Row 2
    {"P_Gkey_18", 0x00eb, 0x2192, L'み', L'ミ'},   // Row 2
    {"P_Gkey_19", 0x00ec, 0x2190, L'ゆ', L'ユ'},   // Row 2
    {"P_Gkey_20", 0x00ed, 0x2191, L'り', L'リ'},   // Row 2
    {"P_Gkey_21", 0x00ee, 0x2193, L'を', L'ヲ'},   // Row 2

    {"P_Gkey_22", 0x00f1, 0x300c, 0x0000, 0x0000}, // Row 3
    {"P_Gkey_23", 0x00df, 0x300d, L'う', L'ウ'},   // Row 3
    {"P_Gkey_24", 0x00c0, 0x201c, L'く', L'ク'},   // Row 3
    {"P_Gkey_25", 0x00c1, 0x201d, L'す', L'ス'},   // Row 3
    {"P_Gkey_26", 0x00c2, 0x0028, L'つ', L'ツ'},   // Row 3
    {"P_Gkey_27", 0x00c4, 0x0029, L'ぬ', L'ヌ'},   // Row 3
    {"P_Gkey_28", 0x00c8, 0x003c, L'ふ', L'フ'},   // Row 3
    {"P_Gkey_29", 0x00c9, 0x003e, L'む', L'ム'},   // Row 3
    {"P_Gkey_30", 0x00ca, 0x007b, L'よ', L'ヨ'},   // Row 3
    {"P_Gkey_31", 0x00cb, 0x007d, L'る', L'ル'},   // Row 3
    {"P_Gkey_32", 0x00cc, 0x2022, L'ん', L'ン'},   // Row 3

    {"P_Gkey_33", 0x00cd, 0x0025, 0x0000, 0x0000}, // Row 4
    {"P_Gkey_34", 0x00ce, 0x203b, L'え', L'エ'},   // Row 4
    {"P_Gkey_35", 0x00cf, 0x3012, L'け', L'ケ'},   // Row 4
    {"P_Gkey_36", 0x00d2, 0x0023, L'せ', L'セ'},   // Row 4
    {"P_Gkey_37", 0x00d3, 0x266d, L'て', L'テ'},   // Row 4
    {"P_Gkey_38", 0x00d4, 0x266a, L'ね', L'ネ'},   // Row 4
    {"P_Gkey_39", 0x00d6, 0x00b1, L'へ', L'ヘ'},   // Row 4
    {"P_Gkey_40", 0x0152, 0x0024, L'め', L'メ'},   // Row 4
    {"P_Gkey_41", 0x00d9, 0x00a2, 0xff01, 0xff01}, // Row 4
    {"P_Gkey_42", 0x00da, 0x00a3, L'れ', L'レ'},   // Row 4
    {"P_Gkey_43", 0x00db, 0x205c, 0x3001, 0x3001}, // Row 4

    {"P_Gkey_44", 0x00dc, 0x005e, 0x0000, 0x0000}, // Row 5
    {"P_Gkey_45", 0x00c7, 0x00b0, L'お', L'オ'},   // Row 5
    {"P_Gkey_46", 0x00d1, 0xff5c, L'こ', L'コ'},   // Row 5
    {"P_Gkey_47", 0x00a1, 0xff0f, L'そ', L'ソ'},   // Row 5
    {"P_Gkey_48", 0x00bf, 0xff3c, L'と', L'ト'},   // Row 5
    {"P_Gkey_49", 0x00ac, 0x221e, L'の', L'ノ'},   // Row 5
    {"P_Gkey_50", 0x00a2, 0x2234, L'ほ', L'ホ'},   // Row 5
    {"P_Gkey_51", 0x00a3, 0x2026, L'も', L'モ'},   // Row 5
    {"P_Gkey_52", 0x00a7, 0x2122, 0xff1f, 0xff1f}, // Row 5
    {"P_Gkey_53", 0x0000, 0x00a9, L'ろ', L'ロ'},   // Row 5
    {"P_Gkey_54", 0x0000, 0x00ae, 0x3002, 0x3002}, // Row 5

    {"P_Gkey_55", 0x00a2, 0x2234, L'ー', L'ー'}, // Row 5
};

const static PaneNameToControlKey csPaneNameToControlKey[23] = {
    {"P_key_LF", VKC_ENTER},
    {"P_key_DELETE", VKC_BACK},
    {"P_key_CAPS", VKC_CAPS},
    {"P_key_SHIFT", VKC_SHIFT},
    {"P_key_SPACE", VKC_SPACE},

    {"P_Gkey_LF", VKC_ENTER},
    {"P_Gkey_DELETE", VKC_BACK},
    {"P_Gkey_SPACE", VKC_SPACE},

    {"W_USEU_prdc_lang", VKC_PREDICT_LANGUAGE},
    {"W_USEU_Chng_sign", VKC_KEYCHANGE_NOTATION},
    {"W_JP_Chng_ABC", VKC_KEYCHANGE_ASCII},
    {"W_JP_Chng_KANA", VKC_KEYCHANGE_KANA},
    {"W_JP_Chng_sign", VKC_KEYCHANGE_NOTATION},

    {"P_Mode_roma_hira", VKC_IMEMODE_ROMAJI_HIRAGANA},
    {"P_Mode_roma_kata", VKC_IMEMODE_ROMAJI_KATAKANA},
    {"P_Mode_direct", VKC_IMEMODE_DIRECT},

    {"P_hiragana", VKC_KANACHANGE_HIRAGANA},
    {"P_katakana", VKC_KANACHANGE_KATAKANA},

    {"P_Gkey_komoji", VKC_CONVERT_SMALL},
    {"P_Gkey_handaku", VKC_CONVERT_HANDAKUTEN},
    {"P_Gkey_dakuten", VKC_CONVERT_DAKUTEN},

    {"P_Mode_kr_eng", VKC_IMEMODE_DIRECT},
    {"P_Mode_kr_han", VKC_IMEMODE_ROMAJI_HIRAGANA},
};

const static VisiblePanes csJPNAsciiVisiblePanes = {
    13,
    24,
    {
        "N_modeSelect_all",
        "P_Mode_direct",
        "P_Mode_roma_hira",
        "P_Mode_roma_kata",
        "N_KeyChange_JP",
        "W_JP_Chng_ABC",
        "W_JP_Chng_KANA",
        "W_JP_Chng_sign",
        "T_JP_Chng_ABC",
        "T_JP_Chng_KANA",
        "T_JP_Chng_sign",
        "T_key_CAPS",
        "T_key_SHIFT",
    },
    {
        "P_key_41",         "T_key_41",         "P_key_42",
        "T_key_42",         "P_key_43",         "T_key_43",
        "N_KeyChange_USEU", "P_Gkey_00",        "P_Gkey_11",
        "P_Gkey_22",        "P_Gkey_33",        "P_Gkey_44",
        "T_Gkey_00",        "T_Gkey_11",        "T_Gkey_22",
        "T_Gkey_33",        "T_Gkey_44",        "W_USEU_prdc_lang",
        "W_USEU_Chng_sign", "T_USEU_prdc_lang", "T_USEU_Chng_sign",
        "P_SHIFTMark",      "P_CAPSMark",       "N_modeSelect_kr",
    }};

extern const PaneNameToCharCodeWithModeAscii csJPKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csUSKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csUKKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csFRKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csDEKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csITKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csESKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csNLKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csKRKeyboard[];
extern const PaneNameToCharCodeWithModeAscii csCNKeyboard[];

const static LanguageDependency csLanguageDependencyData[LANG_MAX] = {
    {csUSKeyboard, &csGridKeyboard[0], &csPaneNameToControlKey[0],
     &csJPNAsciiVisiblePanes, NULL}};

const static LanguageDependency csJapanKanaInput = {
    csJPKeyboard, &csGridKeyboard[0], &csPaneNameToControlKey[0],
    &csJPNAsciiVisiblePanes, NULL};

static u16 GetKeytopForHangle_(u16 wc, bool isCapsOn) {
    static const u16 ALPHA_TO_HANGLE[] = {
        0x3141, // a
        0x3160, // b
        0x314A, // c
        0x3147, // d
        0x3137, // e
        0x3139, // f
        0x314E, // g
        0x3157, // h
        0x3151, // i
        0x3153, // j
        0x314F, // k
        0x3163, // l
        0x3161, // m
        0x315C, // n
        0x3150, // o
        0x3154, // p
        0x3142, // q
        0x3131, // r
        0x3134, // s
        0x3145, // t
        0x3155, // u
        0x314D, // v
        0x3148, // w
        0x314C, // x
        0x315B, // y
        0x314B, // z
    };

    static const u16 ALPHA_TO_HANGLE_SHIFT[] = {
        0x3141, // A
        0x3160, // B
        0x314A, // C
        0x3147, // D
        0x3138, // E
        0x3139, // F
        0x314E, // G
        0x3157, // H
        0x3151, // I
        0x3153, // J
        0x314F, // K
        0x3163, // L
        0x3161, // M
        0x315C, // N
        0x3152, // O
        0x3156, // P
        0x3143, // Q
        0x3132, // R
        0x3134, // S
        0x3146, // T
        0x3155, // U
        0x314D, // V
        0x3149, // W
        0x314C, // X
        0x315B, // Y
        0x314B, // Z
    };

    if (isCapsOn) {
        wc = util::reverseLetterCaseW(wc);
    }

    if (L'a' <= wc && wc <= L'z') {
        return ALPHA_TO_HANGLE[wc - L'a'];
    } else if (L'A' <= wc && wc <= L'Z') {
        return ALPHA_TO_HANGLE_SHIFT[wc - L'A'];
    } else {
        return wc;
    }
}

wchar_t Base::getFocusedCode(wchar_t wc) const {
    wchar_t code = inputform::DeadKeyStream::ToIndependentClass(wc);
    code = mgr().getHWKeyboard()->convertWCCode(code);
    if (mgr().getToolBar()->isQwerty() &&
        mgr().getPCKeyboard()->getTranslateMode() != pctype::Base::TM_DIRECT &&
        mgr().getLanguage() == KR) {
        code = GetKeytopForHangle_(code, this->isCapsOn());
    }

    return code;
}

void Base::create(MEMAllocator* pAllocator) {
    mpAllocator = pAllocator;
}

void Base::init() {
    mCurrentState.outOfLength = FALSE;
    mCurrentState.pLangDep = &csLanguageDependencyData[getLanguage()];

    mKeyState.init();

    CommandReceiver::ChangeKanaMode ck;
    ck.kanaMode = mKeyState.getTranslateMode();
    this->sendCommand(CommandReceiver::CHANGE_KANA_MODE, &ck);
}

void Base::inputCharCode(wchar_t code) {
    sendInputWChar(code, FALSE);
}

void Base::onKey(u32 event, void* pKeyData) {
    wchar_t wc = getWCCode((char*)pKeyData);

    if (gui::EventHandler::EVENT_TRIG != event) {
        return;
    }

    if (!wc) {
        switch (getControlKey((char*)pKeyData)) {
        case VKC_BACK: {
            this->sendCommand(CommandReceiver::DELETE_CHAR, NULL);
        } break;

        case VKC_CAPS:
        case VKC_SHIFT:
            break;

        case VKC_ENTER: {
            this->sendCommand(CommandReceiver::LINEFEED, NULL);
            this->sendCommand(CommandReceiver::RESET_DEAD_KEY, NULL);
        } break;

        case VKC_SPACE: {
            if (mgr().getInputForm()->canConvert()) {
                this->sendCommand(CommandReceiver::INPUT_SPACE, NULL);
            } else {
                sendInputWChar(L' ');
            }
        } break;

        case VKC_KEYCHANGE_ASCII: {
            this->setABC(TRUE);
        } break;

        case VKC_KEYCHANGE_KANA: {
            this->setABC(FALSE);
        } break;

        case VKC_KEYCHANGE_NOTATION: {
            goSignInputMode();
        } break;

        case VKC_PREDICT_LANGUAGE: {
            changePredictLanguage();
        } break;

        case VKC_KEYCHANGE_EUROPE: {
            this->changeAIUInputMode(IM_EURO);
        } break;

        case VKC_IMEMODE_DIRECT: {
            CommandReceiver::ChangeKanaMode ck = {(u32)TM_DIRECT};
            this->sendCommand(CommandReceiver::CHANGE_KANA_MODE, &ck);

            this->setTranslateMode(TM_DIRECT);
        } break;

        case VKC_IMEMODE_ROMAJI_HIRAGANA: {
            CommandReceiver::ChangeKanaMode ck = {(u32)TM_HIRAGANA};
            this->sendCommand(CommandReceiver::CHANGE_KANA_MODE, &ck);

            this->setTranslateMode(TM_HIRAGANA);
        } break;

        case VKC_KANACHANGE_HIRAGANA: {
            mKeyState.setAIUState(Base::KeyState::AIU_STAT_HIRAGANA);
        } break;

        case VKC_KANACHANGE_KATAKANA: {
            mKeyState.setAIUState(Base::KeyState::AIU_STAT_KATAKANA);
        } break;

        case VKC_CONVERT_DAKUTEN: {
            if (mKeyState.allowDakuten()) {
                this->sendCommand(CommandReceiver::CONVERT_DAKUTEN, NULL);
            }
        } break;

        case VKC_CONVERT_HANDAKUTEN: {
            if (mKeyState.allowHandaku()) {
                this->sendCommand(CommandReceiver::CONVERT_HANDAKU, NULL);
            }
        } break;

        case VKC_CONVERT_SMALL: {
            if (mKeyState.allowKomoji()) {
                this->sendCommand(CommandReceiver::CONVERT_SMALL, NULL);
            }
        } break;

        default:
            break;
        }
    } else {
        inputCharCode(wc);
    }
}

void Base::updateFromReceiver(u32 command, void* pData) {
#pragma unused(pData)

    if ((u32)CommandReceiver::GET_PREDICT_MODE == command) {
        return;
    }

    CommandReceiver::ChangePredictMode cmd = {0, FALSE};
    this->sendCommand(CommandReceiver::GET_PREDICT_MODE, &cmd);

    if (((CommandReceiver::CONVERT_DAKUTEN != command) &&
         (CommandReceiver::CONVERT_HANDAKU != command) &&
         (CommandReceiver::CONVERT_SMALL != command) &&
         (CommandReceiver::SCROLL != command) &&
         (CommandReceiver::CHANGE_FIX_MODE != command) &&
         (CommandReceiver::CHANGE_CHAR_INPUTTYPE != command) &&
         (CommandReceiver::IS_INVALID_PREDICT != command)) ||
        (CommandReceiver::OUT_OF_LENGTH == command)) {
        mKeyState.setAIUFlag(NULL);
    }

    if (CommandReceiver::OUT_OF_LENGTH == command) {
        mCurrentState.outOfLength = TRUE;
    }
}

void Base::onActive() {
    CommandReceiver::ChangeKanaMode ck;
    ck.kanaMode = mKeyState.getTranslateMode();
    this->sendCommand(CommandReceiver::CHANGE_KANA_MODE, &ck);
    this->sendCommand(CommandReceiver::RESET_DEAD_KEY, NULL);

    if (mKeyState.isABC()) {
        switch (mKeyState.getTranslateMode()) {
            {
                CommandReceiver::BoolFlag bf;
            case Base::TM_HIRAGANA:
                bf.flag = TRUE;
                goto ChangeInputTypeABC;
                break;

            case Base::TM_KATAKANA:
                bf.flag = FALSE;
                goto ChangeInputTypeABC;
                break;

            ChangeInputTypeABC:
                this->sendCommand(CommandReceiver::CHANGE_CHAR_INPUTTYPE, &bf);
                break;

            default:
                break;
            }
        }
    } else {
        switch (mKeyState.getAIUInputMode()) {
            {
                CommandReceiver::BoolFlag bf;
            case Base::IM_HIRAGANA:
                bf.flag = TRUE;
                goto ChangeInputTypeAIU;
                break;

            case Base::IM_KATAKANA:
                bf.flag = FALSE;
                goto ChangeInputTypeAIU;
                break;

            ChangeInputTypeAIU:
                this->sendCommand(CommandReceiver::CHANGE_CHAR_INPUTTYPE, &bf);
                break;

            default:
                break;
            }
        }
    }

    updateFixMode();
}

void Base::onClose() {}

wchar_t Base::getWCCode(char* pPaneName) {
    return mKeyState.getWCCode(pPaneName);
}

VKeyCode Base::getControlKey(char* pPaneName) {
    return mKeyState.getControlKey(pPaneName);
}

void Base::changeABCInputMode(InputMode inputMode) {
    switch (inputMode) {
    case IM_DEFAULT: {
        mKeyState.setABCState(KeyState::ABC_STAT_ASCII);
        break;
    }

    case IM_HIRAGANA: {
        mKeyState.setABCState(KeyState::ABC_STAT_HIRAGANA);
        break;
    }

    case IM_KATAKANA: {
        mKeyState.setABCState(KeyState::ABC_STAT_KATAKANA);
        break;
    }
    default:
        NW4R_FATAL_ERROR(1384, "illegal Input Mode");
    }
}

void Base::changeAIUInputMode(InputMode inputMode) {
    switch (inputMode) {
    case IM_HIRAGANA: {
        mKeyState.setAIUState(KeyState::AIU_STAT_HIRAGANA);
        break;
    }

    case IM_KATAKANA: {
        mKeyState.setAIUState(KeyState::AIU_STAT_KATAKANA);
        break;
    }
    default:
        NW4R_FATAL_ERROR(1396, "illegal Input Mode");
    }
}

void Base::sendInputWChar(wchar_t wc, bool se) {
#pragma unused(se)
    mCurrentState.outOfLength = FALSE;

    {
        u32 modifier = NULL;
        if (mKeyState.getABCFlag() & KeyState::ABC_STAT_CAPS_LOCK) {
            modifier |= CommandReceiver::CAPS_FLAG;
        }
        if (mKeyState.getABCFlag() & KeyState::ABC_STAT_SHIFT_KEY) {
            modifier |= CommandReceiver::SHIFT_FLAG;
        }

        CommandReceiver::InputCharData data = {wc, modifier, FALSE, TRUE, NULL};
        this->sendCommand(CommandReceiver::INPUT_CHAR, &data);
    }

    if (mKeyState.getABCFlag() & KeyState::ABC_STAT_SHIFT_KEY) {
        LayoutGather* pGather = LayoutGather::Singleton::getInstance();
        if (!pGather->isHoldingShift()) {
            mKeyState.resetABCFlag(KeyState::ABC_STAT_SHIFT_KEY);
        }
    }

    if (!mCurrentState.outOfLength) {
        u32 gridFlag = NULL;

        if (util::KBD_ConvertDakuten(wc) != wc) {
            gridFlag |= KeyState::AIU_STAT_DAKUTEN_FLAG;
        }
        if (util::KBD_ConvertHandaku(wc) != wc) {
            gridFlag |= KeyState::AIU_STAT_HANDAKU_FLAG;
        }
        if (util::KBD_ConvertSmall(wc) != wc) {
            gridFlag |= KeyState::AIU_STAT_KOMOJI_FLAG;
        }

        mKeyState.setAIUFlag(gridFlag);
    }
}

void Base::setLanguage(Language language) {
    KeyboardBase::setLanguage(language);
    mKeyState.setLanguage(language);
}

void Base::updateFixMode() {
    if ((mgr().getToolBar() && !mgr().getToolBar()->isQwerty()) ||
        (JP != getLanguage())) {
        return;
    }

    CommandReceiver::BoolFlag bf = {FALSE};

    if (this->isABC() && KeyState::ABC_STAT_ASCII == mKeyState.getABCState()) {
        bf.flag = TRUE;
    } else {
        bf.flag = FALSE;
    }

    this->sendCommand(CommandReceiver::CHANGE_FIX_MODE, &bf);
}

void Base::setABC(bool abc) {
    mKeyState.setMode((abc) ? KeyState::MODE_ABC : KeyState::MODE_AIU);
    this->sendCommand(CommandReceiver::NOTIFY_CHANGE_MODE, NULL);
}

void Base::setTranslateMode(TranslateMode mode) {
    u32 abcState;
    switch (mode) {
    case TM_DIRECT: {
        abcState = KeyState::ABC_STAT_ASCII;
        break;
    }
    case TM_HIRAGANA: {
        abcState = KeyState::ABC_STAT_HIRAGANA;
        break;
    }
    case TM_KATAKANA: {
        abcState = KeyState::ABC_STAT_KATAKANA;
        break;
    }
    }

    if (mKeyState.getABCState() == abcState) {
        return;
    }
    if (this->getLanguage() == KR || this->getLanguage() == CN) {
        mgr().getInputForm()->onCommand(CommandReceiver::CONFIRM, NULL);
    }

    u32 beforeMode = mKeyState.getABCState();
    mKeyState.setABCState(abcState);

    if (this->getLanguage() == CN) {
        if (mgr().getCandidateBox()) {
            mgr().getCandidateBox()->checkValidation();
        }
    }

    CommandReceiver::ChangeKanaMode ck = {(u32)mode};
    this->sendCommand(CommandReceiver::CHANGE_KANA_MODE, &ck);
    mCurrentState.pLangDep = &csJapanKanaInput;
    this->sendCommand(CommandReceiver::NOTIFY_CHANGE_MODE, NULL);
}

void LayoutByNW4R::setABC(bool abc) {
    changeAnimationAllToNormal();

    if (this->isABC() != abc) {
        if (abc) {
            searchAnmPane("W_JP_Chng_ABC")
                ->changeAnimation(AnmPane::ANM_PUSHED);
            searchAnmPane("W_JP_Chng_KANA")
                ->changeAnimation(AnmPane::ANM_TOGGLE_OFF);
        } else {
            searchAnmPane("W_JP_Chng_KANA")
                ->changeAnimation(AnmPane::ANM_TOGGLE_OFF);
            searchAnmPane("W_JP_Chng_ABC")
                ->changeAnimation(AnmPane::ANM_PUSHED);
        }
    }

    Base::setABC(abc);
}

void Base::KeyState::init() {
    mMode = MODE_ABC;
    if (JP == mLanguage && !mpParent->isOnlyQwerty()) {
        mABCKeyState = ABC_STAT_HIRAGANA;
    } else if ((KR == mLanguage || CN == mLanguage) &&
               mpParent->isLangKeyActive()) {
        mABCKeyState = ABC_STAT_HIRAGANA;
    } else {
        mABCKeyState = ABC_STAT_ASCII;
    }
    mAIUKeyState = AIU_STAT_HIRAGANA;
    this->refresh_();
}

void Base::KeyState::refresh_() {
    if ((JP != mLanguage && KR != mLanguage && CN != mLanguage) ||
        mpParent->isOnlyQwerty()) {
        this->setABCState(ABC_STAT_ASCII);
    }

    if (mLanguage == KR || mLanguage == CN) {
        if (this->getABCState() == ABC_STAT_KATAKANA) {
            this->setABCState(ABC_STAT_HIRAGANA);
        }
    }

    if ((mABCKeyState & ABC_STAT_MASK) == ABC_STAT_ASCII) {
        mpLanguageDependency = &csLanguageDependencyData[mLanguage];
    } else {
        if (mLanguage == JP) {
            mpLanguageDependency = &csJapanKanaInput;
        } else {
            mpLanguageDependency = &csLanguageDependencyData[mLanguage];
        }
    }

    CommandReceiver::BoolFlag fixedFlag;
    CommandReceiver::BoolFlag hiraganaFlag;

    if (this->isABC()) {
        switch (this->getABCState()) {
        case ABC_STAT_ASCII: {
            fixedFlag.flag = TRUE;
            mpParent->sendCommand(CommandReceiver::CHANGE_FIX_MODE, &fixedFlag);
        } break;

        case ABC_STAT_HIRAGANA: {
            fixedFlag.flag = FALSE;
            hiraganaFlag.flag = TRUE;
            mpParent->sendCommand(CommandReceiver::CHANGE_FIX_MODE, &fixedFlag);
            mpParent->sendCommand(CommandReceiver::CHANGE_CHAR_INPUTTYPE,
                                  &hiraganaFlag);
        } break;

        case ABC_STAT_KATAKANA: {
            fixedFlag.flag = FALSE;
            hiraganaFlag.flag = FALSE;
            mpParent->sendCommand(CommandReceiver::CHANGE_FIX_MODE, &fixedFlag);
            mpParent->sendCommand(CommandReceiver::CHANGE_CHAR_INPUTTYPE,
                                  &hiraganaFlag);
        }
        }
    } else {
        switch (this->getAIUState()) {
        case AIU_STAT_HIRAGANA: {
            fixedFlag.flag = FALSE;
            hiraganaFlag.flag = TRUE;
            mpParent->sendCommand(CommandReceiver::CHANGE_FIX_MODE, &fixedFlag);
            mpParent->sendCommand(CommandReceiver::CHANGE_CHAR_INPUTTYPE,
                                  &hiraganaFlag);
        } break;

        case AIU_STAT_KATAKANA: {
            fixedFlag.flag = FALSE;
            hiraganaFlag.flag = FALSE;
            mpParent->sendCommand(CommandReceiver::CHANGE_FIX_MODE, &fixedFlag);
            mpParent->sendCommand(CommandReceiver::CHANGE_CHAR_INPUTTYPE,
                                  &hiraganaFlag);
        }
        }
    }

    if (mpParent) {
        mpParent->refreshState();
    }
}

void Base::KeyState::refreshText(nw4r::lyt::Pane* pRoot) {
    for (u16 i = 0; i < 50; ++i) {
        char tmp[17];
        util::replaceChar(
            tmp, 17, &mpLanguageDependency->pPNToCCTableAscii[i].szPaneName[0],
            NULL, 'T');
        nw4r::lyt::TextBox* pTextBox =
            nw4r::ut::DynamicCast<nw4r::lyt::TextBox*>(
                pRoot->FindPaneByName(tmp));

        if (pTextBox != NULL) {
            wchar_t wctmp[2];
            wctmp[0] = this->getWCCode(i);
            wctmp[1] = NULL;

            if (mLanguage == KR && this->getABCState() == ABC_STAT_HIRAGANA) {
                wctmp[0] = GetKeytopForHangle_(wctmp[0], mpParent->isCapsOn());
            }

            pTextBox->SetString(wctmp);
        }
    }

    for (u16 i = 0; i < 56; ++i) {
        char tmp[17];
        util::replaceChar(
            tmp, 17, &mpLanguageDependency->pPNToCCTableGrid[i].szPaneName[0],
            0, 'T');
        nw4r::lyt::TextBox* pTextBox =
            nw4r::ut::DynamicCast<nw4r::lyt::TextBox*>(
                pRoot->FindPaneByName(tmp));

        if (pTextBox != NULL) {
            u32 index = 0;
            if (this->getAIUState() == AIU_STAT_HIRAGANA) {
                index = 2;
            } else {
                index = 3;
            }

            wchar_t wctmp[2];
            wctmp[0] = mpLanguageDependency->pPNToCCTableGrid[i].wChar[index];
            wctmp[1] = NULL;
            pTextBox->SetString(wctmp);
        }
    }
}

void Base::KeyState::setMode(u32 mode) {
    if (mode == mMode) {
        return;
    }

    mMode = mode;
    this->refresh_();
}

void Base::KeyState::setABCState(u32 abcState) {
    if ((mABCKeyState & ABC_STAT_MASK) == abcState) {
        return;
    }

    mABCKeyState = (mABCKeyState & ~ABC_STAT_MASK) | (abcState & ABC_STAT_MASK);
    this->refresh_();
}

void Base::KeyState::setAIUState(u32 aiuState) {
    if ((mAIUKeyState & AIU_STAT_MASK) == aiuState) {
        return;
    }

    mAIUKeyState = (mAIUKeyState & ~AIU_STAT_MASK) | (aiuState & AIU_STAT_MASK);
    this->refresh_();
}

void Base::KeyState::setABCFlag(u32 abcFlag) {
    if ((mABCKeyState & ~ABC_STAT_MASK) == abcFlag) {
        return;
    }
    mABCKeyState = (mABCKeyState & ABC_STAT_MASK) | (abcFlag & ~ABC_STAT_MASK);

    if (mpParent) {
        mpParent->refreshState();
    }
}

void Base::KeyState::setAIUFlag(u32 aiuFlag) {
    if ((mAIUKeyState & ~AIU_STAT_MASK) == aiuFlag) {
        return;
    }

    mAIUKeyState = (mAIUKeyState & AIU_STAT_MASK) | (aiuFlag & ~AIU_STAT_MASK);
    this->refresh_();
}

void Base::KeyState::resetABCFlag(u32 abcFlag) {
    if ((mABCKeyState & ~ABC_STAT_MASK) == NULL) {
        return;
    }

    mABCKeyState &= ~abcFlag;
    this->refresh_();
}

Base::TranslateMode Base::KeyState::getTranslateMode() const {
    switch (mABCKeyState & ABC_STAT_MASK) {
    case ABC_STAT_ASCII:
        return TM_DIRECT;
    case ABC_STAT_HIRAGANA:
        return TM_HIRAGANA;
    case ABC_STAT_KATAKANA:
        return TM_KATAKANA;
    default:
        return TM_DIRECT;
    }
}

wchar_t Base::KeyState::getWCCode(u32 index) {
    u32 state = NULL;

    if (mABCKeyState & ABC_STAT_CAPS_LOCK) {
        state |= 1;
    }
    if (mABCKeyState & ABC_STAT_SHIFT_KEY) {
        state |= 2;
    }

    wchar_t wc = mpLanguageDependency->pPNToCCTableGrid[index].wChar[state];

    if ((this->isABC()) && (this->getABCState() == ABC_STAT_ASCII)) {
        if (wc == 0x3001) {
            wc = L',';
        } else if (wc == 0x3002) {
            wc = L'.';
        } else if (wc == 0x30FC) {
            wc = L'-';
        } else if (wc == 0x300C) {
            wc = L'[';
        } else if (wc == 0x300D) {
            wc = L']';
        }
    } else if (mpParent->getLanguage() == CN &&
               this->getABCState() == ABC_STAT_HIRAGANA) {
        if (wc == L'[') {
            wc = 0x300A;
        } //! '《'
        else if (wc == L']') {
            wc = 0x300B;
        } //! '》'
        else if (wc == L'.') {
            wc = 0x3002;
        } //! '。'
        else if (wc == L'\'') {
            wc = 0x3001;
        } //! '、'
        else if (wc == L',') {
            wc = 0xFF0C;
        } //! '，'
        else if (wc == L'-') {
            wc = 0xFF0D;
        } //! '―'
        else if (wc == L'_') {
            wc = 0xFF3F;
        } //! '＿'
        else if (wc == L':') {
            wc = 0xFF1A;
        } //! '：'
        else if (wc == L';') {
            wc = 0xFF1B;
        } //! '；'
        else if (wc == L'!') {
            wc = 0xFF01;
        } //! '！'
        else if (wc == L'?') {
            wc = 0xFF1F;
        } //! '？'
        else if (wc == L'(') {
            wc = 0xFF08;
        } //! '（'
        else if (wc == L')') {
            wc = 0xFF09;
        } //! '）'
    }

    return wc;
}

VKeyCode Base::KeyState::getControlKey(char* pPaneName) {
    for (u16 i = 0; i < 3; ++i) {
        if (util::strcmp(&mpLanguageDependency->pPNToCKTable[i].szPaneName[0],
                         &pPaneName[0])) {
            return mpLanguageDependency->pPNToCKTable[i].eVKCode;
        }
    }

    return VKC_LAST;
}

void Base::onlyQwerty(bool onlyQwerty) {
    mIsOnlyQwerty = onlyQwerty;

    if (JP == getLanguage()) {
        if (onlyQwerty) {
            this->setABC(TRUE);
            mKeyState.setABCFlag(0);
            this->changeABCInputMode(IM_DEFAULT);
        } else {
            this->setABC(FALSE);
            this->changeAIUInputMode(IM_HIRAGANA);
        }
    }
}

LayoutByNW4R::~LayoutByNW4R() {
    mpEventHandler->~EventHandler();
    MEMFreeToAllocator(mpAllocator, mpEventHandler);

    nw4rmanager::AnmPane* pFirst = this->getFirstAnmPane();
    while (pFirst) {
        this->removeAnmPane(pFirst);
        pFirst->destroy(mpAllocator);
        pFirst = this->getFirstAnmPane();
    }
}

} // namespace pctype
} // namespace keyboard
} // namespace textinput
