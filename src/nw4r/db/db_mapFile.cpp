#include <nw4r/db.h>

namespace nw4r {
namespace db {

static u8 sMapBuf[512] ALIGN(32);

static s32 sMapBufOffset = -1;

static DVDFileInfo sFileInfo;
static u32 sFileLength;

static MapFile* sMapFileList = NULL;

static u8 (*GetCharPtr_)(const u8* buf) = NULL;

#if !defined(VERSION_HFNJ01_RELEASE)

bool MapFile_Exists() {
    return (sMapFileList != NULL) ? TRUE : FALSE;
}

static u8 GetCharOnMem_(const u8* buf) {
    return *buf;
}

static u8 GetCharOnDvd_(const u8* buf) {
    s32 address = (s32)buf & 0x7FFFFFFF;
    s32 offset = address - sMapBufOffset;

    if (address >= sFileLength) {
        return '\0';
    }

    if (sMapBufOffset < 0 || offset < 0 || offset >= 512) {
        s32 len;
        s32 size = 512;

        sMapBufOffset = ROUND_DOWN(address, 32);
        offset = address - sMapBufOffset;

        if (sMapBufOffset + 512 >= sFileLength) {
            size = ROUND_UP(sFileLength - sMapBufOffset, 32);
        }

        BOOL enabled = OSEnableInterrupts();
        len =
            DVDReadAsyncPrio(&sFileInfo, sMapBuf, size, sMapBufOffset, NULL, 2);
        while (DVDGetCommandBlockStatus(&sFileInfo.cb) != NULL) {
        }
        OSRestoreInterrupts(enabled);

        if (len <= 0) {
            return '\0';
        }
    }

    return sMapBuf[offset];
}

static u8* SearchNextLine_(u8* buf, s32 lines) {
    u8 c;

    if (buf == NULL) {
        return NULL;
    }

    while ((c = GetCharPtr_(buf)) != '\0') {
        if (c == '\n') {
            if (--lines <= 0) {
                return (buf + 1);
            }
        }
        ++buf;
    }

    return NULL;
}

static u8* SearchNextSection_(u8* buf) {
    while (TRUE) {
        buf = SearchNextLine_(buf, 1);
        if (buf == NULL) {
            return NULL;
        }

        if (GetCharPtr_(buf) == '.') {
            return buf;
        }
    }
}

static u8* SearchParam_(u8* lineTop, u32 argNum, u8 splitter) {
    BOOL inArg = FALSE;
    u8* buf = lineTop;

    NW4R_NULL_ASSERT(GetCharPtr_, 434);

    if (buf == NULL) {
        return NULL;
    }

    while (TRUE) {
        u8 c = GetCharPtr_(buf);

        if (c == '\0' || c == '\n') {
            return NULL;
        }

        if (inArg) {
            if (c == splitter) {
                inArg = FALSE;
            }
        } else {
            if (c != splitter) {
                if (argNum-- == 0) {
                    return buf;
                }
                inArg = TRUE;
            }
        }
        ++buf;
    }
}

static u32 XStrToU32_(const u8* str) {
    u32 val = 0;
    NW4R_NULL_ASSERT(str, 488);
    NW4R_NULL_ASSERT(GetCharPtr_, 489);

    while (TRUE) {
        u32 num;
        u8 c = GetCharPtr_(str);

        if ('0' <= c && c <= '9') {
            num = (u32)(c - '0');
        } else if ('a' <= c && c <= 'z') {
            num = (u32)(c - 'a' + 0xA);
        } else if ('A' <= c && c <= 'Z') {
            num = (u32)(c - 'A' + 0xA);
        } else {
            return val;
        }

        if (val >= (0x1 << 28)) {
            return NULL;
        }
        val = val * 0x10 + num;
        ++str;
    }
}

static u32 CopySymbol_(const u8* buf, u8* str, u32 strLenMax, u8 splitter) {
    u32 cnt = NULL;

    while (TRUE) {
        u8 c = GetCharPtr_(buf++);
        if (c == splitter || c == '\0' || c == '\n') {
            *str = '\0';
            return cnt;
        }

        *str++ = c;

        if (++cnt >= strLenMax - 1) {
            *str = '\0';
            return cnt;
        }
    }
}

static bool QuerySymbolToMapFile_(u8* buf, const OSModuleInfo* moduleInfo,
                                  u32 address, u8* strBuf, u32 strBufSize) {
    OSSectionInfo* sectionInfo = NULL;
    u32 sectionCnt;

    if (moduleInfo != NULL) {
        sectionInfo = OS_GET_SECTION_INFO(moduleInfo);
        sectionCnt = moduleInfo->numSections;
    }

    while (TRUE) {
        u32 offset = 0;

        buf = SearchNextSection_(buf);
        buf = SearchNextLine_(buf, 3);

        if (sectionInfo != NULL) {
            offset = sectionInfo->offset;
            if (address < offset || address >= offset + sectionInfo->size) {
                goto next_section;
            }
        }

        while (TRUE) {
            u8* param;
            u32 startAddr;
            u32 size;

            buf = SearchNextLine_(buf, 1);
            if (buf == NULL) {
                return FALSE;
            }

            if ((param = SearchParam_(buf, 1, ' ')) == NULL) {
                break;
            }
            size = XStrToU32_(param);

            if ((param = SearchParam_(buf, 2, ' ')) == NULL) {
                break;
            }
            startAddr = XStrToU32_(param);
            if (startAddr == NULL) {
                continue;
            }
            startAddr += offset;

            if (address < startAddr || startAddr + size <= address) {
                continue;
            }

            if ((param = SearchParam_(buf, 5, ' ')) == NULL) {
                *strBuf = '\0';
                return TRUE;
            }

            if (GetCharPtr_(param) == '.') {
                continue;
            }

            CopySymbol_(param, strBuf, strBufSize, ' ');
            return TRUE;
        }

    next_section:
        if (sectionInfo != NULL) {
            if (--sectionCnt == 0) {
                return FALSE;
            }
            ++sectionInfo;
        }
    }
}

static bool QuerySymbolToSingleMapFile_(MapFile* pMapFile, u32 address,
                                        u8* strBuf, u32 strBufSize) {
    if (pMapFile->pMapBuf != NULL) {
        GetCharPtr_ = GetCharOnMem_;
        return QuerySymbolToMapFile_(pMapFile->pMapBuf, pMapFile->pModuleInfo,
                                     address, strBuf, strBufSize);
    } else if (pMapFile->fileEntry >= 0) {
        u8* buf = (u8*)0x80000000;
        bool ret;

        if (!DVDFastOpen(pMapFile->fileEntry, &sFileInfo)) {
            goto ret_false;
        }

        sFileLength = sFileInfo.size;
        GetCharPtr_ = GetCharOnDvd_;
        ret = QuerySymbolToMapFile_(buf, pMapFile->pModuleInfo, address, strBuf,
                                    strBufSize);

        DVDClose(&sFileInfo);
        return ret;
    }

ret_false:
    *strBuf = '\0';
    return FALSE;
}

bool MapFile_QuerySymbol(u32 address, u8* strBuf, u32 strBufSize) {
    MapFile* pMap = sMapFileList;
    while (pMap != NULL) {
        if (QuerySymbolToSingleMapFile_(pMap, address, strBuf, strBufSize)) {
            return TRUE;
        }
        pMap = pMap->pNext;
    }

    return FALSE;
}
#endif

} // namespace db
} // namespace nw4r
