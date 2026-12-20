#include <nw4r/ut.h>

namespace nw4r {
namespace ut {

NW4R_UT_RTTI_DEF_DERIVED(NandFileStream, FileStream);

void NandFileStream::NandAsyncCallback_(s32 result, NANDCommandBlock* pBlock) {
    NandFileStream* p = reinterpret_cast<NandFileStreamInfo*>(pBlock)->stream;

    p->mIsBusy = false;
    p->mAsyncResult = result;

    if (p->mCallback != NULL) {
        p->mCallback(result, p, p->mArg);
    }
}

void NandFileStream::Initialize_() {
    mCanRead = false;
    mCanWrite = false;

    mCloseOnDestroyFlg = false;
    mCloseEnableFlg = false;

    mAvailable = false;
    mIsBusy = false;

    mCallback = NULL;
    mArg = NULL;
    mAsyncResult = NAND_RESULT_OK;

    mFileInfo.stream = this;
}

NandFileStream::NandFileStream(const char* path, u32 openFlag) {
    Initialize_();
    Open(path, openFlag);
}

NandFileStream::NandFileStream(const NANDFileInfo* openedFile, u32 openFlag,
                               bool closeEnable) {
    Initialize_();
    Open(openedFile, openFlag, closeEnable);
}

NandFileStream::~NandFileStream() {
    if (mCloseOnDestroyFlg) {
        Close();
    }
}

bool NandFileStream::Open(const char* path, u32 openFlag) {
    if (mCloseOnDestroyFlg) {
        Close();
    }

    mCanRead = openFlag & NAND_ACCESS_READ;
    mCanWrite = openFlag & NAND_ACCESS_WRITE;

    if (NANDOpen(path, &mFileInfo.nandInfo, openFlag) != NAND_RESULT_OK) {
        return false;
    }

    if (mCanRead) {
        u32 fileSize;

        if (NANDGetLength(&mFileInfo.nandInfo, &fileSize) != NAND_RESULT_OK) {
            NANDClose(&mFileInfo.nandInfo);
            return false;
        }

        mFilePosition.SetFileSize(fileSize);
    }

    mFilePosition.Seek(0, SEEK_ORIGIN_BEG);

    mCloseOnDestroyFlg = true;
    mCloseEnableFlg = true;
    mAvailable = true;

    return true;
}

bool NandFileStream::Open(const NANDFileInfo* openedFile, u32 openFlag,
                          bool closeEnable) {
    if (mCloseOnDestroyFlg) {
        Close();
    }

    mCanRead = openFlag & NAND_ACCESS_READ;
    mCanWrite = openFlag & NAND_ACCESS_WRITE;

    mFileInfo.nandInfo = *openedFile;

    if (mCanRead) {
        u32 fileSize;
        if (NANDGetLength(&mFileInfo.nandInfo, &fileSize) != NAND_RESULT_OK) {
            if (closeEnable) {
                NANDClose(&mFileInfo.nandInfo);
            }
            return false;
        }
        mFilePosition.SetFileSize(fileSize);
    }

    mFilePosition.Seek(0, SEEK_ORIGIN_BEG);

    mCloseOnDestroyFlg = false;
    mCloseEnableFlg = closeEnable;
    mAvailable = true;

    return true;
}

void NandFileStream::Close() {
    if (mCloseEnableFlg && mAvailable) {
        NANDClose(&mFileInfo.nandInfo);
        mAvailable = false;
    }
}

s32 NandFileStream::Read(void* buf, u32 length) {
    NANDSeek(&mFileInfo.nandInfo, mFilePosition.Tell(), NAND_SEEK_BEG);

    s32 result = NANDRead(&mFileInfo.nandInfo, buf, length);
    if (result > 0) {
        mFilePosition.Skip(result);
    }

    return result;
}

bool NandFileStream::ReadAsync(void* pDst, u32 size, StreamCallback pCallback,
                               void* pCallbackArg) {
    mCallback = pCallback;
    mArg = pCallbackArg;
    mIsBusy = true;

    NANDSeek(&mFileInfo.nandInfo, mFilePosition.Tell(), NAND_SEEK_BEG);

    bool success =
        NANDReadAsync(&mFileInfo.nandInfo, pDst, size, NandAsyncCallback_,
                      &mFileInfo.nandBlock) == NAND_RESULT_OK;

    if (success) {
        mFilePosition.Skip(size);
    } else {
        mIsBusy = false;
    }

    return success;
}

s32 NandFileStream::Write(const void* pSrc, u32 size) {
    NANDSeek(&mFileInfo.nandInfo, mFilePosition.Tell(), NAND_SEEK_BEG);
    s32 result = NANDWrite(&mFileInfo.nandInfo, pSrc, size);

    if (result > 0) {
        mFilePosition.Append(result);
    }
    return result;
}

bool NandFileStream::WriteAsync(const void* pSrc, u32 size,
                                StreamCallback pCallback, void* pCallbackArg) {
    mCallback = pCallback;
    mArg = pCallbackArg;
    mIsBusy = true;

    NANDSeek(&mFileInfo.nandInfo, mFilePosition.Tell(), NAND_SEEK_BEG);

    s32 result = NANDWriteAsync(&mFileInfo.nandInfo, pSrc, size,
                                NandAsyncCallback_, &mFileInfo.nandBlock);

    if (result == NAND_RESULT_OK) {
        mFilePosition.Append(size);
    } else {
        mIsBusy = false;
    }

    return result == NAND_RESULT_OK;
}

void NandFileStream::Seek(s32 offset, u32 origin) {
    mFilePosition.Seek(offset, origin);
}

} // namespace ut
} // namespace nw4r
