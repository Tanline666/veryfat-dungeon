#ifndef NW4R_UT_NAND_FILE_STREAM_H
#define NW4R_UT_NAND_FILE_STREAM_H
#include <nw4r/types_nw4r.h>

#include <nw4r/ut/FileStream.h>

#include <revolution/NAND.h>

namespace nw4r {
namespace ut {

/**
 * @~english @brief Class for sequentially accessing files on the NAND.
 * @~japanese @brief
 * NAND上のファイルへのシーケンシャルアクセス操作をするためのクラス。
 */
class NandFileStream : public FileStream {
public:
    NW4R_UT_RTTI_DECL(NandFileStream);

public:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     *
     * @~english @param path Path of file to open
     * @~japanese @param path オープンするファイルへのパス
     * @~english @param openFlag Properties of an already opened file
     * @~japanese @param openFlag 既にオープン済みのファイルの属性
     */
    NandFileStream(const char* path, u32 openFlag);
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     *
     * @~english @param openedFile Pointer to info of an already opened file
     * @~japanese @param openedFile 既にオープン済みのファイルの情報へのポインタ
     * @~english @param openFlag If creating a new file stream based on an
     * already opened file, said file's properties
     * @~japanese @param openFlag
     * 既にオープン済みのファイルを元にファイルストリームを作成すれば、そのファイルの属性
     * @param closeEnable
     */
    NandFileStream(const NANDFileInfo* openedFile, u32 openFlag,
                   bool closeEnable);
    /**
     * @~english @brief Destructor
     * @~japanese @brief デストラクタ
     */
    virtual ~NandFileStream(); // at 0xC

    /**
     * @~english @brief Opens a specified file on the NAND.
     * @~japanese @brief NAND上の指定したファイルをオープンする。
     *
     * @~english @param path Path of file to open
     * @~japanese @param path オープンするファイルへのパス
     * @~english @param openFlag If creating a new file stream based on an
     * already opened file, said file's properties
     * @~japanese @param openFlag
     * 既にオープン済みのファイルを元にファイルストリームを作成すれば、そのファイルの属性
     * @~english @return TRUE if successful
     * @~japanese @return 成功したらTRUE
     */
    bool Open(const char* path, u32 openFlag);
    /**
     * @~english @brief Opens a specified file on the NAND.
     * @~japanese @brief NAND上の指定したファイルをオープンする。
     *
     * @~english @param openedFile Pointer to info of an already opened file
     * @~japanese @param openedFile 既にオープン済みのファイルの情報へのポインタ
     * @~english @param openFlag If creating a new file stream based on an
     * already opened file, said file's properties
     * @~japanese @param openFlag
     * 既にオープン済みのファイルを元にファイルストリームを作成すれば、そのファイルの属性
     * @param closeEnable
     * @~english @return TRUE if successful
     * @~japanese @return 成功したらTRUE
     */
    bool Open(const NANDFileInfo* openedFile, u32 openFlag, bool closeEnable)
        DECOMP_DONT_INLINE;

    /**
     * @~english @brief Closes a currently opened file stream.
     * @~japanese @brief 現在オープンしているファイルストリームをクローズする。
     */
    virtual void Close(); // at 0x10

    /**
     * @~english @brief Reads data from a NAND file into a buffer.
     * @~japanese @brief NAND上のファイルから、バッファへデータを読み出す。
     *
     * @~english @param buf Pointer to buffer storing the read data
     * @~japanese @param buf 読み込んだデータを格納するバッファへのポインタ
     * @~english @param length Size of data to be read
     * @~japanese @param length 読み込むデータのサイズ
     * @return s32
     */
    virtual s32 Read(void* buf, u32 length); // at 0x14
    virtual bool ReadAsync(void* pDst, u32 size, StreamCallback pCallback,
                           void* pCallbackArg); // at 0x18

    virtual s32 Write(const void* pSrc, u32 size); // at 0x1C
    virtual bool WriteAsync(const void* pSrc, u32 size,
                            StreamCallback pCallback,
                            void* pCallbackArg); // at 0x20

    virtual void Seek(s32 offset, u32 origin); // at 0x44

    virtual bool IsBusy() const {
        return mIsBusy;
    } // at 0x24

    virtual u32 Tell() const {
        return mFilePosition.Tell();
    } // at 0x58
    virtual u32 GetSize() const {
        return mFilePosition.GetFileSize();
    } // at 0x40

    virtual bool CanAsync() const {
        return true;
    } // at 0x28
    virtual bool CanSeek() const {
        return true;
    } // at 0x50
    virtual bool CanRead() const {
        return mCanRead;
    } // at 0x2C
    virtual bool CanWrite() const {
        return mCanWrite;
    } // at 0x30
    virtual bool CanCancel() const {
        return false;
    } // at 0x54

    virtual u32 GetOffsetAlign() const {
        return 1;
    } // at 0x34
    virtual u32 GetSizeAlign() const {
        return 32;
    } // at 0x38
    virtual u32 GetBufferAlign() const {
        return 32;
    } // at 0x3C

private:
    struct NandFileStreamInfo {
        NANDCommandBlock nandBlock; // at 0x0
        NANDFileInfo nandInfo;      // at 0xBC
        NandFileStream* stream;     // at 0x148
    };

private:
    static void NandAsyncCallback_(s32 result, NANDCommandBlock* pBlock);

    void Initialize_();

private:
    FilePosition mFilePosition;   // at 0x14
    NandFileStreamInfo mFileInfo; // at 0x1C
    bool mCanRead;                // at 0x164
    bool mCanWrite;               // at 0x165
    volatile bool mIsBusy;        // at 0x166
    bool mCloseOnDestroyFlg;      // at 0x167
    bool mCloseEnableFlg;         // at 0x168
};

} // namespace ut
} // namespace nw4r

#endif
