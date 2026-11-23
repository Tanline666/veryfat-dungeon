#include <nw4r/lyt.h>

#include <revolution/ARC.h>

#include <cstring>

/******************************************************************************
 *
 * Utility functions
 *
 ******************************************************************************/
namespace {

s32 FindNameResource(ARCHandle* pHandle, const char* pName) {
    s32 entryNum = -1;

    ARCDir dir;
    BOOL bSuccess = ARCOpenDir(pHandle, ".", &dir);
    NW4R_ASSERT(bSuccess, 48);

    ARCDirEntry dirEntry;
    while (ARCReadDir(&dir, &dirEntry)) {
        if (dirEntry.isDir) {
            bSuccess = ARCChangeDir(pHandle, dirEntry.name);
            NW4R_ASSERT(bSuccess, 57);
            entryNum = FindNameResource(pHandle, pName);
            bSuccess = ARCChangeDir(pHandle, "..");
            NW4R_ASSERT(bSuccess, 60);

            if (entryNum != -1) {
                break;
            }
        } else {
            if (std::stricmp(pName, dirEntry.name) == 0) {
                entryNum = dirEntry.entryNum;
                break;
            }
        }
    }

    bSuccess = ARCCloseDir(&dir);
    NW4R_ASSERT(bSuccess, 77);
    return entryNum;
}

void* GetResourceSub(ARCHandle* pHandle, const char* pRootDir, u32 type,
                     const char* pName, u32* pSize) {

    s32 entrynum = -1;

    if (ARCConvertPathToEntrynum(pHandle, pRootDir) != -1) {
        if (ARCChangeDir(pHandle, pRootDir)) {
            if (type == 0) {
                entrynum = FindNameResource(pHandle, pName);
            } else {
                char resDir[4 + 1];
                resDir[0] = type >> 24;
                resDir[1] = type >> 16;
                resDir[2] = type >> 8;
                resDir[3] = type >> 0;
                resDir[4] = '\0';

                if (ARCConvertPathToEntrynum(pHandle, resDir) != -1 &&
                    ARCChangeDir(pHandle, resDir)) {

                    entrynum = ARCConvertPathToEntrynum(pHandle, pName);
                    ARCChangeDir(pHandle, "..");
                }
            }

            ARCChangeDir(pHandle, "..");
        }
    }

    if (entrynum != -1) {
        ARCFileInfo info;
        ARCFastOpen(pHandle, entrynum, &info);

        void* pResource = ARCGetStartAddrInMem(&info);

        if (pSize != NULL) {
            *pSize = ARCGetLength(&info);
        }

        ARCClose(&info);
        return pResource;
    }

    return NULL;
}

} // namespace

namespace nw4r {
namespace lyt {

FontRefLink::FontRefLink() : mpFont(NULL) {}

void FontRefLink::Set(const char* name, ut::Font* pFont) {
    NW4R_ASSERT(std::strlen(name) < FONTNAMEBUF_MAX, 163);
    //! @bug Unsafe string operations. Assertion does not work in product
#if defined(BUG_FIX) && defined(PRODUCT)
    std::strncpy(mFontName, name, ARRAY_SIZE(mFontName));
#else
    std::strcpy(mFontName, name);
#endif
    mpFont = pFont;
}

/******************************************************************************
 *
 * Implementation details
 *
 ******************************************************************************/
namespace detail {

ut::Font* FindFont(FontRefLinkList* pFontList, const char* pName) {
    NW4R_UT_LINKLIST_FOREACH (it, *pFontList, {
        if (std::strcmp(pName, it->GetFontName()) == 0) {
            return it->GetFont();
        }
    })

    return NULL;
}

} // namespace detail

/******************************************************************************
 *
 * ArcResourceAccessor
 *
 ******************************************************************************/
ArcResourceAccessor::ArcResourceAccessor() : mArcBuf(NULL) {}

bool ArcResourceAccessor::Attach(void* archiveStart,
                                 const char* resourceRootDirectory) {
    NW4R_ASSERT(!IsAttached(), 220);
    NW4R_NULL_ASSERT(archiveStart, 221);
    NW4R_NULL_ASSERT(resourceRootDirectory, 222);

    BOOL bSuccess = ARCInitHandle(archiveStart, &mArcHandle);
    if (!bSuccess) {
        return FALSE;
    }
    mArcBuf = archiveStart;

    std::strncpy(mResRootDir, resourceRootDirectory, ROOTPATH_MAX - 1);
    mResRootDir[ROOTPATH_MAX - 1] = '\0';

    return TRUE;
}

void* ArcResourceAccessor::GetResource(u32 type, const char* pName,
                                       u32* pSize) {

    return GetResourceSub(&mArcHandle, mResRootDir, type, pName, pSize);
}

bool ArcResourceLink::Set(void* archiveStart,
                          const char* resourceRootDirectory) {
    NW4R_NULL_ASSERT(archiveStart, 286);
    NW4R_NULL_ASSERT(resourceRootDirectory, 287);

    BOOL bSuccess = ARCInitHandle(archiveStart, &mArcHandle);
    if (!bSuccess) {
        return FALSE;
    }

    std::strncpy(mResRootDir, resourceRootDirectory, ROOTPATH_MAX - 1);
    mResRootDir[ROOTPATH_MAX - 1] = '\0';

    return TRUE;
}

ut::Font* ArcResourceAccessor::GetFont(const char* pName) {
    return detail::FindFont(&mFontList, pName);
}

MultiArcResourceAccessor::MultiArcResourceAccessor() {}

MultiArcResourceAccessor::~MultiArcResourceAccessor() {
    DetachAll();
}

void MultiArcResourceAccessor::Attach(ArcResourceLink* pLink) {
    NW4R_NULL_ASSERT(pLink, 371);

    mArcList.PushBack(pLink);
}

void MultiArcResourceAccessor::DetachAll() {
    mArcList.Clear();
}

void* MultiArcResourceAccessor::GetResource(u32 resType, const char* name,
                                            u32* pSize) {
    NW4R_UT_LINKLIST_FOREACH(it, mArcList, {
        ARCHandle* pArcHandle = it->GetArcHandle();
        if (void* resPtr = GetResourceSub(pArcHandle, it->GetResRootDir(), resType, name, pSize)) {
            return resPtr;
        };
    })

    return NULL;
}

void MultiArcResourceAccessor::RegistFont(FontRefLink* pLink) {
    NW4R_NULL_ASSERT(pLink, 472);

    mFontList.PushBack(pLink);
}

ut::Font* MultiArcResourceAccessor::GetFont(const char* name) {
    return detail::FindFont(&mFontList, name);
}

} // namespace lyt
} // namespace nw4r
