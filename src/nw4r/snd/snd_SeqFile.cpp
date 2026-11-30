#include <nw4r/snd.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {
namespace detail {

bool SeqFileReader::IsValidFileHeader(const void* pSeqBin) {
    const ut::BinaryFileHeader* pFileHeader =
        static_cast<const ut::BinaryFileHeader*>(pSeqBin);

    if (pFileHeader->signature != SIGNATURE) {
        return false;
    }

    if (pFileHeader->version < NW4R_VERSION(1, 0)) {
        return false;
    }

    if (pFileHeader->version > VERSION) {
        return false;
    }

    return true;
}

SeqFileReader::SeqFileReader(const void* pSeqBin)
    : mHeader(NULL), mDataBlock(NULL) {
    if (!IsValidFileHeader(pSeqBin)) {
        return;
    }

    mHeader = static_cast<const SeqFile::Header*>(pSeqBin);

    mDataBlock = static_cast<const SeqFile::DataBlock*>(
        ut::AddOffsetToPtr(mHeader, mHeader->dataBlockOffset));
}

const void* SeqFileReader::GetBaseAddress() const {
    return ut::AddOffsetToPtr(mDataBlock, mDataBlock->baseOffset);
}

bool SeqFileReader::ReadOffsetByLabel(const char* labelName,
                                      u32* offsetPtr) const {
    NW4R_NULL_ASSERT(offsetPtr, 117);

    const SeqFile::LabelBlock* labelBlock =
        reinterpret_cast<const SeqFile::LabelBlock*>(ut::AddOffsetToPtr(
            mHeader, Util::ReadBigEndian(mHeader->labelBlockOffset)));
    if (labelBlock == NULL) {
        return FALSE;
    }

    const size_t labelNameLen = strlen(labelName);

    for (int index = 0;
         index < Util::ReadBigEndian(labelBlock->labelInfoTable.count);
         index++) {
        const u32 ofs = labelBlock->labelInfoTable.item[index];
        const SeqFile::LabelInfo* labelInfo =
            reinterpret_cast<const SeqFile::LabelInfo*>(
                ut::AddOffsetToPtr(labelBlock, Util::ReadBigEndian(ofs) + 8));

        NW4R_NULL_ASSERT(labelInfo, 133);

        if (labelNameLen != Util::ReadBigEndian(labelInfo->nameLen)) {
            continue;
        }
        if (strncmp(labelName, &labelInfo->name, labelNameLen) != NULL) {
            continue;
        }

        *offsetPtr = Util::ReadBigEndian(labelInfo->offset);
        return TRUE;
    }

    return FALSE;
}

} // namespace detail
} // namespace snd
} // namespace nw4r
