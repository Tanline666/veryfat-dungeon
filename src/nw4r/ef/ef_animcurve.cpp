#include <nw4r/ef.h>

namespace nw4r {

namespace ef {

#define U8_RAND_CLAMP(val, tbl, random)                                        \
    val = *tbl++;                                                              \
    val += *tbl++ * (random >> 16) / 32768;                                    \
    if (val < 0) {                                                             \
        val = 0;                                                               \
    }                                                                          \
    if (val > 255) {                                                           \
        val = 255;                                                             \
    }

// clang-format off

static u8 gCountStandBit[256] = {
    0,  1,  1,  2,  1,  2,  2,  3,  1,  2,  2,  3,  2,  3,  3,  4, 
    1,  2,  2,  3,  2,  3,  3,  4,  2,  3,  3,  4,  3,  4,  4,  5, 
    1,  2,  2,  3,  2,  3,  3,  4,  2,  3,  3,  4,  3,  4,  4,  5, 
    2,  3,  3,  4,  3,  4,  4,  5,  3,  4,  4,  5,  4,  5,  5,  6, 
    1,  2,  2,  3,  2,  3,  3,  4,  2,  3,  3,  4,  3,  4,  4,  5, 
    2,  3,  3,  4,  3,  4,  4,  5,  3,  4,  4,  5,  4,  5,  5,  6, 
    2,  3,  3,  4,  3,  4,  4,  5,  3,  4,  4,  5,  4,  5,  5,  6, 
    3,  4,  4,  5,  4,  5,  5,  6,  4,  5,  5,  6,  5,  6,  6,  7, 
    1,  2,  2,  3,  2,  3,  3,  4,  2,  3,  3,  4,  3,  4,  4,  5, 
    2,  3,  3,  4,  3,  4,  4,  5,  3,  4,  4,  5,  4,  5,  5,  6, 
    2,  3,  3,  4,  3,  4,  4,  5,  3,  4,  4,  5,  4,  5,  5,  6, 
    3,  4,  4,  5,  4,  5,  5,  6,  4,  5,  5,  6,  5,  6,  6,  7, 
    2,  3,  3,  4,  3,  4,  4,  5,  3,  4,  4,  5,  4,  5,  5,  6, 
    3,  4,  4,  5,  4,  5,  5,  6,  4,  5,  5,  6,  5,  6,  6,  7, 
    3,  4,  4,  5,  4,  5,  5,  6,  4,  5,  5,  6,  5,  6,  6,  7, 
    4,  5,  5,  6,  5,  6,  6,  7,  5,  6,  6,  7,  6,  7,  7,  8
};

static u8 gMSB[256] = {
    0x0,  0x1,  0x2,  0x2,  0x4,  0x4,  0x4,  0x4,  0x8,  0x8,  0x8,  0x8,  0x8,  0x8,  0x8,  0x8, 
    0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10,  0x10, 
    0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20, 
    0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20,  0x20, 
    0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40, 
    0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40, 
    0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40, 
    0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40,  0x40, 
    0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80, 
    0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80, 
    0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80, 
    0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80, 
    0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80, 
    0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80, 
    0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80, 
    0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80,  0x80
};

// clang-format on

static u8 CntBit1(u8 x) {
    return gCountStandBit[x];
}

static u8 GetMSB(u8 x) {
    return gMSB[x];
}

static void getAnimHeaders(u8* pHead, AnimCurveHeader** header,
                           AnimCurveKey** key, AnimCurveRandom** random,
                           AnimCurveRandomTable** randomTable,
                           AnimCurveNameTable** nameTable) {
    NW4R_POINTER_ASSERT(pHead, 112);

    *header = reinterpret_cast<AnimCurveHeader*>(pHead);
    *key = reinterpret_cast<AnimCurveKey*>(reinterpret_cast<u8*>(*header) +
                                           sizeof(AnimCurveHeader));
    *random = reinterpret_cast<AnimCurveRandom*>(reinterpret_cast<u8*>(*key) +
                                                 (*header)->keyTable);
    *randomTable = reinterpret_cast<AnimCurveRandomTable*>(
        reinterpret_cast<u8*>(*random) + (*header)->rangeTable);
    *nameTable = reinterpret_cast<AnimCurveNameTable*>(
        reinterpret_cast<u8*>(*randomTable) + (*header)->randomTable);
}

static inline void calcTick(const u32 life, const AnimCurveHeader* header,
                            const u32 origTick, u16* tick, f32* tickF32,
                            u32* resDiv) {
    NW4R_POINTER_ASSERT(header, 135);
    NW4R_POINTER_ASSERT(tick, 136);
    NW4R_POINTER_ASSERT(tickF32, 137);
    NW4R_POINTER_ASSERT(resDiv, 138);

    *resDiv = NULL;

    if (header->frameLength <= 1) {
        *tick = 0;
        *tickF32 = 0;
        *resDiv = origTick;
        return;
    }

    if ((header->processFlag & AC_PROC_FLAG_INFLOOP) == FALSE &&
        header->loopCount <= 1) {
        if ((header->processFlag & AC_PROC_FLAG_FITTING) == FALSE) {
            if (origTick >= header->frameLength - 1) {
                *tick = header->frameLength - 1;
            } else {
                *tick = origTick;
            }

            *tickF32 = *tick;
        } else {
            if (life == 1) {
                *tickF32 = header->frameLength - 1;
            } else {
                *tickF32 =
                    (f32)(header->frameLength - 1) / (life - 1) * origTick;

                if (*tickF32 > header->frameLength - 1) {
                    *tickF32 = header->frameLength - 1;
                }
            }

            *tick = *tickF32;
        }
    } else {
        if ((header->processFlag & AC_PROC_FLAG_FITTING) == FALSE) {
            u32 div = origTick / (header->frameLength - 1);
            *resDiv = div;

            if ((header->processFlag & AC_PROC_FLAG_TURN) == FALSE) {

                if ((header->processFlag & AC_PROC_FLAG_INFLOOP) == FALSE &&
                    div >= header->loopCount) {
                    *tick = header->frameLength - 1;
                    *resDiv = header->loopCount - 1;
                } else {
                    *tick = origTick - div * (header->frameLength - 1);
                }
            } else {
                if ((header->processFlag & AC_PROC_FLAG_INFLOOP) == FALSE &&
                    div >= header->loopCount) {

                    if ((header->loopCount % 2) == 0) {
                        *tick = 0;
                    } else {
                        *tick = header->frameLength - 1;
                    }

                    *resDiv = header->loopCount - 1;
                } else {

                    if ((div & 1) == NULL) {
                        *tick = origTick - div * (header->frameLength - 1);
                    } else {
                        *tick = header->frameLength - 1 -
                                (origTick - div * (header->frameLength - 1));
                    }
                }
            }

            *tickF32 = *tick;

        } else {

            if (origTick >= life - 1) {
                if ((header->processFlag & AC_PROC_FLAG_TURN) == FALSE ||
                    (header->loopCount % 2) != NULL) {

                    *tick = header->frameLength - 1;
                } else {
                    *tick = NULL;
                }

                *tickF32 = *tick;
                *resDiv = header->loopCount - 1;
            } else {
                f32 rate = (f32)(header->frameLength - 1) / (life - 1) *
                           header->loopCount;
                u32 div = origTick * rate / (header->frameLength - 1);
                *resDiv = div;

                f32 pos = origTick * rate - div * (header->frameLength - 1);

                if ((header->processFlag & AC_PROC_FLAG_TURN) == FALSE) {
                    *tickF32 = pos;
                } else {
                    if ((div & 1) == NULL) {
                        *tickF32 = pos;
                    } else {
                        *tickF32 = header->frameLength - 1 - pos;
                    }
                }

                *tick = *tickF32;
            }
        }
    }
}

static inline void calcTickStep(const u32 life, const AnimCurveHeader* header,
                                const u32 origTick, u16* tick, f32* tickF32,
                                u32* resDiv, bool* final) {
    *resDiv = NULL;
    *final = FALSE;

    if ((header->processFlag & AC_PROC_FLAG_INFLOOP) == FALSE &&
        header->loopCount <= 1) {

        if ((header->processFlag & AC_PROC_FLAG_FITTING) == FALSE) {

            if (origTick >= header->frameLength) {
                *tick = header->frameLength;
            } else {
                *tick = origTick;
            }
        } else {
            *tick = header->frameLength * origTick / life;
        }
    } else {
        if ((header->processFlag & AC_PROC_FLAG_FITTING) == FALSE) {

            if (header->frameLength <= 1 ||
                (header->processFlag & AC_PROC_FLAG_TURN) == FALSE) {

                u32 div = origTick / header->frameLength;

                if ((header->processFlag & AC_PROC_FLAG_INFLOOP) == FALSE &&
                    div >= header->loopCount) {

                    *tick = header->frameLength;
                    *resDiv = header->loopCount - 1;
                } else {
                    *tick = origTick - div * header->frameLength;
                    *resDiv = div;
                }
            } else {
                u32 div = origTick / (header->frameLength - 1);
                *resDiv = div;

                if ((header->processFlag & AC_PROC_FLAG_INFLOOP) == FALSE &&
                    div >= header->loopCount) {

                    if ((header->loopCount % 2) == 0) {

                        if (div == header->loopCount &&
                            origTick - div * (header->frameLength - 1) ==
                                NULL) {

                            *final = TRUE;
                        }

                        *tick = NULL;
                    } else {
                        *tick = header->frameLength - 1;
                    }

                    *resDiv = header->loopCount - 1;
                } else {
                    if ((div & 1) == NULL) {
                        *tick = origTick - div * (header->frameLength - 1);
                    } else {
                        *tick = (header->frameLength - 1) -
                                (origTick - div * (header->frameLength - 1));
                    }
                }
            }
        } else {
            if (origTick >= life) {
                if ((header->processFlag & AC_PROC_FLAG_TURN) == FALSE ||
                    (header->loopCount % 2) != 0) {
                    *tick = header->frameLength;
                } else {
                    *tick = NULL;
                }

                *resDiv = header->loopCount - 1;
            } else {

                if (header->frameLength <= 1 ||
                    (header->processFlag & AC_PROC_FLAG_TURN) == FALSE) {

                    f32 rate = static_cast<f32>(header->frameLength) / life *
                               header->loopCount;
                    u32 div =
                        static_cast<u32>(origTick * rate / header->frameLength);
                    *resDiv = div;
                    *tick = static_cast<u16>(origTick * rate -
                                             div * header->frameLength);

                } else {
                    // clang-format off
                    f32 rate = (static_cast<f32>(header->frameLength - 1) *
                                    header->loopCount + 1) / life;
                    // clang-format on
                    u32 normTick = static_cast<u32>(origTick * rate);
                    u32 div = normTick / (header->frameLength - 1);
                    *resDiv = div;

                    if (div >= header->loopCount) {
                        if ((header->loopCount % 2) == 0) {
                            if (origTick == life - 1) {
                                *final = TRUE;
                            }

                            *tick = NULL;
                        } else {
                            *tick = header->frameLength - 1;
                        }

                        *resDiv = header->loopCount - 1;
                    } else {
                        if ((div & 1) == NULL) {
                            *tick = normTick - div * (header->frameLength - 1);
                        } else {
                            *tick =
                                (header->frameLength - 1) -
                                (normTick - div * (header->frameLength - 1));
                        }
                    }
                }
            }
        }
    }

    *tickF32 = *tick;
}

inline void searchKey(int& frameIdx, bool& onKey, u16& loFrame, u16& hiFrame,
                      int tick, f32 tickF32, u8* ptrBase, int framesize,
                      int start, int end) {
    int lo = start;
    int hi = end;
    int md = (lo + hi) / 2;

    bool isInt = (fabsf(tick - tickF32) < FLT_EPSILON);

    loFrame = *(reinterpret_cast<u16*>(ptrBase + lo * framesize));

    if (tick < loFrame) {
        frameIdx = lo;
        onKey = TRUE;
        return;
    }

    if (tick == loFrame) {
        frameIdx = lo;
        if (lo == end) {
            onKey = TRUE;
        } else {
            onKey = isInt;
            if (!isInt) {
                hiFrame =
                    *(reinterpret_cast<u16*>(ptrBase + (lo + 1) * framesize));
            }
        }

        return;
    }

    hiFrame = *(reinterpret_cast<u16*>(ptrBase + hi * framesize));
    if (hiFrame <= tick) {
        frameIdx = hi;
        onKey = TRUE;
        return;
    }

    u16 mdFrame = *(reinterpret_cast<u16*>(ptrBase + md * framesize));

    while (lo < md) {
        if (tick == mdFrame) {
            frameIdx = md;
            onKey = isInt;
            if (!isInt) {
                loFrame = mdFrame;
                hiFrame = *(reinterpret_cast<u16*>(ptrBase +
                                                   (frameIdx + 1) * framesize));
            }
            return;
        }

        if (mdFrame < tick) {
            lo = md;
            loFrame = mdFrame;
        } else {
            hi = md;
            hiFrame = mdFrame;
        }

        md = (lo + hi) / 2;
        mdFrame = *(reinterpret_cast<u16*>(ptrBase + md * framesize));
    }

    frameIdx = lo;
    onKey = FALSE;
    return;
}

const bool SEARCHKEYINDEX_FRONT = true;
const bool SEARCHKEYINDEX_BACK = false;

inline void searchKeyIndex(int& frameIdx, int tick, u8* ptrBase, int framesize,
                           int start, int end, bool searchFront) {
    NW4R_POINTER_ASSERT(ptrBase, 588);

    int lo = start;
    int hi = end;
    int md = (lo + hi) / 2;

    u16 loFrame = *(reinterpret_cast<u16*>(ptrBase + lo * framesize));
    if (tick < loFrame || (tick == loFrame && searchFront)) {
        frameIdx = lo;
        return;
    }

    u16 hiFrame = *(reinterpret_cast<u16*>(ptrBase + hi * framesize));
    if (hiFrame < tick || (tick == hiFrame && !searchFront)) {
        frameIdx = hi;
        return;
    }

    u16 mdFrame = *(reinterpret_cast<u16*>(ptrBase + md * framesize));

    while (lo < md) {
        if (tick == mdFrame) {
            if (searchFront) {
                hi = md;
                hiFrame = mdFrame;
            } else {
                lo = md;
                loFrame = mdFrame;
            }
        } else if (mdFrame < tick) {
            lo = md;
            loFrame = mdFrame;
        } else {
            hi = md;
            hiFrame = mdFrame;
        }

        md = (lo + hi) / 2;
        mdFrame = *(reinterpret_cast<u16*>(ptrBase + md * framesize));
    }

    frameIdx = lo;
    return;
}

static inline u8 AnimCurveInterpolate(u32 posF, u8 valL, u8 valH, u8 type) {
    if (valL == valH) {
        return valL;
    }

    switch (type & 3) {
    case 0:
        return ((posF * (static_cast<int>(valH) - valL)) >> 16) + valL;
    case 1: {
        f32 p = posF / 65536.0f;
        if (type == 1) {
            return valL + (valH - valL) * (3.0F - 2.0F * p) * p * p;
        } else {
            f32 p1;
            f32 p2;

            if (((type >> 2) & 1) == FALSE) {
                p2 = NULL;
            } else {
                p2 = 1.5f;
            }

            if (((type >> 3) & 1) == FALSE) {
                p1 = NULL;
            } else {
                p1 = 1.5f;
            }

            f32 result = valL + (valH - valL) * p *
                                    ((p1 + p2 - 2) * p * p +
                                     (-2.0f * p1 - p2 + 3) * p + p1);
            if (result < 0) {
                return 0;
            }
            if (result > 255) {
                return 255;
            }

            return result;
        }
    } break;

    case 2:
        return valL;
    }

    NW4R_ASSERT(0, 711);
    return NULL;
}

static inline void CalcTurnDiv(const AnimCurveHeader* header,
                               const AnimCurveKey* key, int frameIdx, u32* divL,
                               u32* divH) {
    NW4R_POINTER_ASSERT(header, 769);
    NW4R_POINTER_ASSERT(key, 770);
    NW4R_POINTER_ASSERT(divL, 771);
    NW4R_POINTER_ASSERT(divH, 772);

    *divH = *divL;

    if ((header->processFlag & AC_PROC_FLAG_TURN) != FALSE &&
        ((header->processFlag & AC_PROC_FLAG_INFLOOP) != FALSE ||
         header->loopCount > 1)) {

        if ((*divL % 2) == 0 && (frameIdx + 1 >= key->count - 1) &&
            ((header->processFlag & AC_PROC_FLAG_INFLOOP) != FALSE ||
             *divL < header->loopCount - 1)) {

            ++*divH;
        }

        if ((*divL % 2) != 0 && frameIdx == 0 && *divL > 0) {
            ++*divL;
        }
    }
}

void AnimCurveExecuteU8(u8* mCmdList, u8* target, u32 origTick, u16 randomSeed,
                        u32 life) {

    NW4R_POINTER_ASSERT(mCmdList, 796);
    NW4R_POINTER_ASSERT(target, 797);

    if (*mCmdList == NW4R_EF_MAGIC_ANIMBAKED) {
        return AnimBakedExecuteU8(mCmdList, target, origTick, life);
    }

    u8 enableFlag = mCmdList[3];

    u8 endBitmap = GetMSB(enableFlag);
    int elemCount = CntBit1(enableFlag);
    if (elemCount == NULL) {
        return;
    }

    const int KEY_FLAG = 2;
    const int KEY_CURVETYPE = 4;
    const int KEY_PARAM1 = 12;
    const int KEY_END = (12 + elemCount + 1) & ~1;

    const int framesize = KEY_END;

    AnimCurveHeader* header;
    AnimCurveKey* key;
    AnimCurveRandom* random;
    AnimCurveRandomTable* randomTable;
    AnimCurveNameTable* nameTable;
    getAnimHeaders(mCmdList, &header, &key, &random, &randomTable, &nameTable);

    const int RNDRANGE_SIZE = elemCount * 2;
    const int RNDSET_SIZE = elemCount * 2;

    f32 tickF32;
    u16 tick;
    u32 divL, divH;
    calcTick(life, header, origTick, &tick, &tickF32, &divL);
    divH = divL;

    u8* ptrBase = reinterpret_cast<u8*>(key) + 4;
    u8* ptrFixed;

    int frameIdx;
    bool onKey;
    u16 loFrame;
    u16 hiFrame;
    searchKey(frameIdx, onKey, loFrame, hiFrame, tick, tickF32, ptrBase,
              framesize, 0, key->count - 1);

    if (onKey) {
        ptrFixed = ptrBase + frameIdx * framesize + KEY_PARAM1;

        if (*(ptrFixed - KEY_PARAM1 + KEY_FLAG) == NULL) {
            for (u16 b = 1; b <= endBitmap; b <<= 1) {
                if ((enableFlag & b) != NULL) {
                    *target = *ptrFixed++;
                }
                ++target;
            }
            return;
        } else {
            u16 randIdx = *reinterpret_cast<u16*>(ptrFixed);
            u32 rand =
                RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
            u8* tbl;

            if ((*(ptrFixed - KEY_PARAM1 + KEY_FLAG) & 2) == NULL) {
                tbl = random->datas + randIdx * RNDRANGE_SIZE;
            } else {
                tbl = randomTable->datas +
                      ((rand >> 16) % randomTable->count) * RNDSET_SIZE;
                rand = RANDOM_NEXT(rand);
            }

            int val;
            for (u16 b = 1; b <= endBitmap; b <<= 1) {
                if ((enableFlag & b) != FALSE) {
                    U8_RAND_CLAMP(val, tbl, rand);
                    *target = val;
                }

                if (!NW4R_EF_HAS_BIT(header->processFlag, AC_PROC_FLAG_SYNC)) {
                    rand = RANDOM_NEXT(rand);
                }

                ++target;
            }
        }
        return;
    }

    CalcTurnDiv(header, key, frameIdx, &divL, &divH);

    u32 posF = (tickF32 - loFrame) * 65536;
    posF /= (hiFrame - loFrame);

    u8* ptrL = ptrBase + frameIdx * framesize + KEY_PARAM1;
    u8* ptrH = ptrBase + (frameIdx + 1) * framesize + KEY_PARAM1;
    u8* type =
        reinterpret_cast<u8*>(ptrBase + frameIdx * framesize + KEY_CURVETYPE);

    const bool isRandL = (*(ptrL - KEY_PARAM1 + KEY_FLAG) != 0);
    const bool isRandH = (*(ptrH - KEY_PARAM1 + KEY_FLAG) != 0);

    if (!isRandL && !isRandH) {
        for (u16 b = 1; b <= endBitmap; b <<= 1) {
            if ((enableFlag & b) != 0) {
                *target = AnimCurveInterpolate(posF, *ptrL, *ptrH, *type);
                ptrL++;
                ptrH++;
            }

            ++type;
            ++target;
        }
    } else if (isRandL && !isRandH) {
        u16 randIdx = *reinterpret_cast<u16*>(ptrL);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);

        u8* tbl;
        if ((*(ptrL - KEY_PARAM1 + KEY_FLAG) & 2) == FALSE) {
            tbl = random->datas + randIdx * RNDRANGE_SIZE;
        } else {
            tbl = randomTable->datas +
                  ((rand >> 16) % randomTable->count) * RNDSET_SIZE;
            rand = RANDOM_NEXT(rand);
        }

        int val;

        for (u16 b = 1; b <= endBitmap; b <<= 1) {
            if ((enableFlag & b) != FALSE) {
                U8_RAND_CLAMP(val, tbl, rand);
                *target = AnimCurveInterpolate(posF, val, *ptrH, *type);
                ptrH++;
            }

            if (!NW4R_EF_HAS_BIT(header->processFlag, AC_PROC_FLAG_SYNC)) {
                rand = RANDOM_NEXT(rand);
            }
            ++type;
            ++target;
        }
    } else if (!isRandL && isRandH) {
        u16 randIdx = *reinterpret_cast<u16*>(ptrH);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divH);

        u8* tbl;

        if ((*(ptrH - KEY_PARAM1 + KEY_FLAG) & 2) == FALSE) {
            tbl = random->datas + randIdx * RNDRANGE_SIZE;
        } else {
            tbl = random->datas +
                  ((rand >> 16) % randomTable->count) * RNDSET_SIZE;
            rand = RANDOM_NEXT(rand);
        }

        int val;

        for (u16 b = 1; b <= endBitmap; b <<= 1) {
            if ((enableFlag & b) != FALSE) {
                U8_RAND_CLAMP(val, tbl, rand);
                *target = AnimCurveInterpolate(posF, *ptrL, val, *type);
                ptrL++;
            }

            if (!NW4R_EF_HAS_BIT(header->processFlag, AC_PROC_FLAG_SYNC)) {
                rand = RANDOM_NEXT(rand);
            }
            ++type;
            ++target;
        }
    } else {
        u16 randIdx = *reinterpret_cast<u16*>(ptrL);
        u32 randL = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);

        u8* tblL;

        if ((*(ptrL - KEY_PARAM1 + KEY_FLAG) & 2) == FALSE) {
            tblL = random->datas + randIdx * RNDRANGE_SIZE;
        } else {
            tblL = randomTable->datas +
                   ((randL >> 16) % randomTable->count) * RNDSET_SIZE;
            randL = RANDOM_NEXT(randL);
        }

        randIdx = *reinterpret_cast<u16*>(ptrH);
        u32 randH = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divH);

        u8* tblH;

        if ((*(ptrH - KEY_PARAM1 + KEY_FLAG) & 2) == FALSE) {
            tblH = random->datas + randIdx * RNDRANGE_SIZE;
        } else {
            tblH = randomTable->datas +
                   ((randH >> 16) % randomTable->count) * RNDSET_SIZE;
            randH = RANDOM_NEXT(randH);
        }

        int valL;
        int valH;

        for (u16 b = 1; b <= endBitmap; b <<= 1) {

            if ((enableFlag & b) != FALSE) {

                U8_RAND_CLAMP(valL, tblL, randL);
                if (!NW4R_EF_HAS_BIT(header->processFlag, AC_PROC_FLAG_SYNC)) {
                    randL = RANDOM_NEXT(randL);
                }

                U8_RAND_CLAMP(valH, tblH, randH);
                if (!NW4R_EF_HAS_BIT(header->processFlag, AC_PROC_FLAG_SYNC)) {
                    randH = RANDOM_NEXT(randH);
                }

                *target = AnimCurveInterpolate(posF, valL, valH, *type);
            } else {
                if (!NW4R_EF_HAS_BIT(header->processFlag, AC_PROC_FLAG_SYNC)) {
                    randL = RANDOM_NEXT(randL);
                    randH = RANDOM_NEXT(randH);
                }
            }

            ++type;
            ++target;
        }
    }

    return;
}

static void createChild(u8* ptrFixed, u16 randomSeed, AnimCurveHeader* header,
                        AnimCurveNameTable* nameTable,
                        AnimCurveRandomTable* randomTable, Particle* pp,
                        u32 div) {
    NW4R_POINTER_ASSERT(ptrFixed, 1773);
    NW4R_POINTER_ASSERT(header, 1774);
    NW4R_POINTER_ASSERT(nameTable, 1775);
    NW4R_POINTER_ASSERT(randomTable, 1776);
    NW4R_POINTER_ASSERT(pp, 1777);

    const int KEY_CURVETYPE = 4;
    const int KEY_FLAG = 2;
    const int KEY_RNDIDX = 12;
    const int KEY_END = 24;

    const int RNDSET_SIZE = KEY_END - KEY_RNDIDX;

    struct ChildData {
        EmitterInheritSetting inheritSetting; // at 0x0
        u16 name;                             // at 0xA
    };

    enum ChildType { CHILDTYPE_PARTICLE = 0, CHILDTYPE_EMITTER = 1 };

    ChildData* childData;

    if (*(ptrFixed + KEY_FLAG) == NULL) {
        childData = reinterpret_cast<ChildData*>(ptrFixed + KEY_RNDIDX);
    } else {
        u16 randIdx = *reinterpret_cast<u16*>(ptrFixed + KEY_RNDIDX);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, div);

        if ((*(ptrFixed + KEY_FLAG) & 2) == FALSE) {
            NW4R_ASSERT(0, 1811);
        } else {
            if (randomTable->count == NULL) {
                return;
            }
            childData = reinterpret_cast<ChildData*>(
                randomTable->datas +
                ((rand >> 16) % randomTable->count) * RNDSET_SIZE);
        }
    }

    EmitterResource* eh = reinterpret_cast<EmitterResource*>(
        nameTable->datas[childData->name].work);
    if (eh != NULL) {
        if (childData->inheritSetting.type == CHILDTYPE_PARTICLE) {
            pp->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddParticleCreation(&childData->inheritSetting,
                                                     pp, eh, pp->mCalcRemain);
        } else {
            pp->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddEmitterCreation(&childData->inheritSetting,
                                                    pp, eh, pp->mCalcRemain);
        }
    }
}

void AnimCurveExecuteChild(u8* mCmdList, Particle* pp, u32 origTick,
                           u16 randomSeed, u32 life) {
    NW4R_POINTER_ASSERT(mCmdList, 1847);
    NW4R_POINTER_ASSERT(pp, 1848);

    AnimCurveHeader* header;
    AnimCurveKey* key;
    AnimCurveRandom* random;
    AnimCurveRandomTable* randomTable;
    AnimCurveNameTable* nameTable;
    getAnimHeaders(mCmdList, &header, &key, &random, &randomTable, &nameTable);

    f32 dummy;
    u16 tick;
    u32 div;
    bool final;
    calcTickStep(life, header, origTick, &tick, &dummy, &div, &final);

    u16 nextTick;
    u32 nextDiv;
    bool dummybool;
    calcTickStep(life, header, origTick + 1, &nextTick, &dummy, &nextDiv,
                 &dummybool);

    const int KEY_CURVETYPE = 4;
    const int KEY_FLAG = 2;
    const int KEY_RNDIDX = 12;
    const int KEY_END = 24;

    struct KeyChild {
        u16 frame;       // at 0x0
        u8 flag;         // at 0x2
        u8 reserved;     // at 0x3
        u8 curveType[8]; // at 0x4
        union {
            u16 randIdx;

            struct {
                EmitterInheritSetting inheritSetting;
                u16 nameIdx;
            } normal;
        } u; // at 0xC
    };

    const int RNDSET_SIZE = KEY_END - KEY_RNDIDX;

    const int framesize = KEY_END;

    u8* ptrBase = reinterpret_cast<u8*>(key) + 4;
    u8* ptrFixed;

    int frameIdx;

    if (div == nextDiv) {
        if (tick == nextTick) {
            if (!final) {
                return;
            }

            nextDiv = div + 1;
            nextTick = 1;
        }

        if (tick < nextTick) {
            searchKeyIndex(frameIdx, tick, ptrBase, framesize, 0,
                           key->count - 1, SEARCHKEYINDEX_FRONT);

            for (ptrFixed = ptrBase + frameIdx * framesize;
                 frameIdx < key->count; ptrFixed += framesize, ++frameIdx) {
                u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                if (frame < tick) {
                    continue;
                }

                if (nextTick <= frame) {
                    break;
                }

                createChild(ptrFixed, randomSeed, header, nameTable,
                            randomTable, pp, div);
            }
        } else {
            searchKeyIndex(frameIdx, tick, ptrBase, framesize, 0,
                           key->count - 1, SEARCHKEYINDEX_BACK);

            for (ptrFixed = ptrBase + frameIdx * framesize; frameIdx >= 0;
                 ptrFixed -= framesize, --frameIdx) {
                u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                if (tick < frame) {
                    continue;
                }

                if (frame <= nextTick) {
                    break;
                }

                createChild(ptrFixed, randomSeed, header, nameTable,
                            randomTable, pp, div);
            }
        }
    } else {
        NW4R_ASSERT(div < nextDiv, 1958);

        if (NW4R_EF_HAS_BIT(header->processFlag, AC_PROC_FLAG_TURN)) {
            if (div % 2 == 0) {
                searchKeyIndex(frameIdx, tick, ptrBase, framesize, 0,
                               key->count - 1, SEARCHKEYINDEX_FRONT);

                for (ptrFixed = ptrBase + frameIdx * framesize;
                     frameIdx < key->count; ptrFixed += framesize, ++frameIdx) {
                    u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                    if (frame < tick) {
                        continue;
                    }

                    if (frame == header->frameLength - 1) {
                        break;
                    }

                    createChild(ptrFixed, randomSeed, header, nameTable,
                                randomTable, pp, div);
                }
            } else {
                searchKeyIndex(frameIdx, tick, ptrBase, framesize, 0,
                               key->count - 1, SEARCHKEYINDEX_BACK);

                for (ptrFixed = ptrBase + frameIdx * framesize; frameIdx >= 0;
                     ptrFixed -= framesize, --frameIdx) {
                    u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                    if (tick < frame) {
                        continue;
                    }

                    if (frame == 0) {
                        break;
                    }

                    createChild(ptrFixed, randomSeed, header, nameTable,
                                randomTable, pp, div);
                }
            }

            for (u32 d = div + 1; d < nextDiv; d++) {
                if (div % 2 == 0) {
                    frameIdx = 0;
                    for (ptrFixed = ptrBase + frameIdx * framesize;
                         frameIdx < key->count;
                         ptrFixed += framesize, ++frameIdx) {
                        u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                        if (frame == header->frameLength - 1) {
                            break;
                        }

                        createChild(ptrFixed, randomSeed, header, nameTable,
                                    randomTable, pp, div);
                    }
                } else {
                    frameIdx = key->count - 1;
                    for (ptrFixed = ptrBase + frameIdx * framesize;
                         frameIdx >= 0; ptrFixed -= framesize, --frameIdx) {
                        u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                        if (frame == 0) {
                            break;
                        }

                        createChild(ptrFixed, randomSeed, header, nameTable,
                                    randomTable, pp, div);
                    }
                }
            }

            if (nextDiv % 2 == 0) {
                frameIdx = 0;
                for (ptrFixed = ptrBase + frameIdx * framesize;
                     frameIdx < key->count; ptrFixed += framesize, ++frameIdx) {
                    u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                    if (nextTick <= frame) {
                        break;
                    }

                    createChild(ptrFixed, randomSeed, header, nameTable,
                                randomTable, pp, div);
                }
            } else {
                frameIdx = key->count - 1;
                for (ptrFixed = ptrBase + frameIdx * framesize; frameIdx >= 0;
                     ptrFixed -= framesize, --frameIdx) {
                    u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                    if (nextTick >= frame) {
                        break;
                    }

                    createChild(ptrFixed, randomSeed, header, nameTable,
                                randomTable, pp, div);
                }
            }
        } else {
            {
                searchKeyIndex(frameIdx, tick, ptrBase, framesize, 0,
                               key->count - 1, SEARCHKEYINDEX_FRONT);

                for (ptrFixed = ptrBase + frameIdx * framesize;
                     frameIdx < key->count; ptrFixed += framesize, ++frameIdx) {

                    u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                    if (frame < tick) {
                        continue;
                    }

                    createChild(ptrFixed, randomSeed, header, nameTable,
                                randomTable, pp, div);
                }
            }

            for (u32 d = div + 1; d < nextDiv; d++) {
                {
                    frameIdx = 0;
                    for (ptrFixed = ptrBase + frameIdx * framesize;
                         frameIdx < key->count;
                         ptrFixed += framesize, ++frameIdx) {
                        createChild(ptrFixed, randomSeed, header, nameTable,
                                    randomTable, pp, div);
                    }
                }
            }

            {
                frameIdx = 0;
                for (ptrFixed = ptrBase + frameIdx * framesize;
                     frameIdx < key->count; ptrFixed += framesize, ++frameIdx) {
                    u16 frame = *(reinterpret_cast<u16*>(ptrFixed));

                    if (nextTick <= frame) {
                        break;
                    }

                    createChild(ptrFixed, randomSeed, header, nameTable,
                                randomTable, pp, div);
                }
            }
        }
    }

    return;
}

} // namespace ef
} // namespace nw4r
