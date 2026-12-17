#include <nw4r/db.h>

using namespace nw4r::ut;

namespace nw4r {
namespace db {

template <typename T>
MEMiHeapHead* DbgPrintBase<T>::mHeapHandle = MEM_HEAP_INVALID_HANDLE;
template <typename T> DbgPrintBase<T>* DbgPrintBase<T>::mInstance = NULL;

template <typename T>
DbgPrintBase<T>::DbgPrintBase(Color textColor, const Font* font)
    : mFont(font), mTextColor(textColor), mFontSize(-1.0f), mVisible(TRUE) {
    NW4R_UT_LIST_INIT(mTextList, DbgText);
}

template <typename T> DbgPrintBase<T>::~DbgPrintBase() {}

template <typename T> DbgPrintBase<T>* DbgPrintBase<T>::GetInstance() {
    return mInstance;
}

template <typename T>
void DbgPrintBase<T>::Initialize(void* buffer, u32 size, Color textColor) {
    NW4R_POINTER_ASSERT(buffer, 123);
    NW4R_MIN_ASSERT(size, 1, 124);

    SetBuffer(buffer, size);
    mInstance = new DbgPrintBase<T>(textColor);
}

template <typename T>
void DbgPrintBase<T>::Initialize(void* buffer, u32 size, const Font& font,
                                 Color textColor) {
    SetBuffer(buffer, size);
    mInstance = new DbgPrintBase<T>(textColor, &font);
}

template <typename T> void DbgPrintBase<T>::SetFont(const Font& font) {
    mFont = &font;
}

template <typename T> const Font* DbgPrintBase<T>::GetFont() const {
    NW4R_POINTER_ASSERT(this, 195);
    return mFont;
}

template <typename T> void DbgPrintBase<T>::SetTextColor(Color color) {
    NW4R_POINTER_ASSERT(this, 212);
    mTextColor = color;
}

template <typename T> f32 DbgPrintBase<T>::GetFontSize() const {
    NW4R_POINTER_ASSERT(this, 227);
    return mFontSize;
}

template <typename T> void DbgPrintBase<T>::SetFontSize(f32 size) {
    NW4R_POINTER_ASSERT(this, 246);
    mFontSize = size;
}

template <typename T> Color DbgPrintBase<T>::GetTextColor() const {
    NW4R_POINTER_ASSERT(this, 263);
    return mTextColor;
}

template <typename T> void DbgPrintBase<T>::SetVisible(bool bVisible) {
    NW4R_POINTER_ASSERT(this, 280);
    mVisible = bVisible;
}

template <typename T> bool DbgPrintBase<T>::IsVisible() const {
    NW4R_POINTER_ASSERT(this, 297);
    return mVisible;
}

template <typename T>
void DbgPrintBase<T>::Registerf(int x, int y, const T* format, ...) {
    NW4R_POINTER_ASSERT(format, 325);

    std::va_list args;
    va_start(args, format);
    VRegisterf(x, y, 1, format, args);
    va_end(args);
}

template <typename T>
void DbgPrintBase<T>::Registerf(int x, int y, int time, const T* format, ...) {
    NW4R_POINTER_ASSERT(format, 351);

    std::va_list args;
    va_start(args, format);
    VRegisterf(x, y, time, format, args);
    va_end(args);
}

template <typename T>
void DbgPrintBase<T>::VRegisterf(int x, int y, int time, const T* format,
                                 std::va_list args) {
    NW4R_POINTER_ASSERT(format, 377);

    int alignment = (time == 1) ? -4 : 4;
    const u32 maxAvailable = MEMGetAllocatableSizeForExpHeap(mHeapHandle);
    const u32 bufferSize = (maxAvailable - SIZE_OF_DBGTEXT - 4) / 2;
    T* buffer;

    MEMSetGroupIDForExpHeap(mHeapHandle, EXPHEAP_GROUP_ID_DBGTEXT);
    buffer = reinterpret_cast<T*>(
        MEMAllocFromExpHeapEx(mHeapHandle, bufferSize, alignment));

    if (buffer != NULL) {
        int length =
            TextWriterBase<T>::VSNPrintf(buffer, bufferSize, format, args);
        Register(x, y, time, buffer, length);

        MEMFreeToExpHeap(mHeapHandle, buffer);
    }
}

template <typename T>
void DbgPrintBase<T>::Register(int x, int y, int time, const T* string,
                               int length) {
    NW4R_POINTER_ASSERT(this, 414);
    NW4R_POINTER_ASSERT(string, 415);
    NW4R_MIN_ASSERT(length, 0, 416);
    NW4R_ASSERT(mHeapHandle != MEM_HEAP_INVALID_HANDLE, 417);

    u32 size = SIZE_OF_DBGTEXT + length;
    int alignment = (time == 1) ? 4 : -4;
    DbgText* dbgText;

    MEMSetGroupIDForExpHeap(mHeapHandle, EXPHEAP_GROUP_ID_DBGTEXT);
    dbgText = reinterpret_cast<DbgText*>(
        MEMAllocFromExpHeapEx(mHeapHandle, size, alignment));

    if (dbgText == NULL) {
        return;
    }

    dbgText->x = x;
    dbgText->y = y;
    dbgText->time = time;
    dbgText->length = length;
    memcpy(dbgText->text, string, static_cast<size_t>(length));

    List_Append(&mTextList, dbgText);
}

template <typename T>
void DbgPrintBase<T>::Registf(int x, int y, const T* format, ...) {
    std::va_list args;
    va_start(args, format);
    VRegisterf(x, y, 1, format, args);
    va_end(args);
}

template <typename T>
void DbgPrintBase<T>::Registf(int x, int y, int time, const T* format, ...) {
    std::va_list args;
    va_start(args, format);
    VRegisterf(x, y, time, format, args);
    va_end(args);
}

template <typename T>
void DbgPrintBase<T>::VRegistf(int x, int y, int time, const T* format,
                               std::va_list args) {
    VRegisterf(x, y, time, format, args);
}

template <typename T>
void DbgPrintBase<T>::Regist(int x, int y, int time, const T* string,
                             int length) {
    Register(x, y, time, string, length);
}

template <typename T> void DbgPrintBase<T>::Unregister(DbgText* dbgText) {
    NW4R_POINTER_ASSERT(this, 452);
    NW4R_POINTER_ASSERT(dbgText, 453);
    NW4R_ASSERT(mHeapHandle != MEM_HEAP_INVALID_HANDLE, 454);

    List_Remove(&mTextList, dbgText);
    MEMFreeToExpHeap(mHeapHandle, dbgText);
}

template <typename T> void DbgPrintBase<T>::Reset() {
    NW4R_POINTER_ASSERT(this, 482);

    if (mHeapHandle != MEM_HEAP_INVALID_HANDLE) {
        DbgText* dbgText = GetFirstText();

        while (dbgText != NULL) {
            DbgText* next = GetNextText(dbgText);
            Unregister(dbgText);
            dbgText = next;
        }
    }

    NW4R_UT_LIST_INIT(mTextList, DbgText);
}

template <typename T> void DbgPrintBase<T>::Flush() {
    DbgText* dbgText;
    TextWriterBase<T> writer;

    if (mFont == NULL) {
        return;
    }

    writer.SetFont(*mFont);
    writer.SetTextColor(mTextColor);

    if (mFontSize >= 0.0f) {
        writer.SetFontSize(mFontSize);
    }

    writer.SetupGX();

    dbgText = GetFirstText();
    while (dbgText != NULL) {
        DbgText* next = GetNextText(dbgText);
        if (mVisible) {
            writer.SetCursor(dbgText->x, dbgText->y);
            writer.Print(dbgText->text, dbgText->length);
        }

        dbgText->time--;
        if (dbgText->time <= 0) {
            Unregister(dbgText);
        }

        dbgText = next;
    }
}

template <typename T> void DbgPrintBase<T>::Flush(int x, int y, int w, int h) {
    {
        Mtx44 matrix;

        f32 near = 0.0f;
        f32 far = 1.0f;
        f32 left = x;
        f32 top = y;
        f32 right = x + w;
        f32 bottom = y + h;

        C_MTXOrtho(matrix, top, bottom, left, right, near, far);
        GXSetProjection(matrix, GX_ORTHOGRAPHIC);
    }

    {
        Mtx matrix;
        MTXIdentity(matrix);
        GXLoadPosMtxImm(matrix, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
    }

    Flush();
}

template <typename T> void DbgPrintBase<T>::SetBuffer(void* buffer, u32 size) {
    mHeapHandle = MEMCreateExpHeap(buffer, size);
}

template <typename T> void* DbgPrintBase<T>::ReleaseBuffer() {
    void* addr = NULL;

    if (mHeapHandle != MEM_HEAP_INVALID_HANDLE) {
        delete mInstance;

        addr = MEMGetHeapStartAddress(mHeapHandle);
        MEMDestroyExpHeap(mHeapHandle);
        mHeapHandle = MEM_HEAP_INVALID_HANDLE;
        mInstance = NULL;
    }

    return addr;
}

template <typename T> void* DbgPrintBase<T>::operator new(size_t size) {
    NW4R_ASSERT(mHeapHandle != MEM_HEAP_INVALID_HANDLE, 674);

    MEMSetGroupIDForExpHeap(mHeapHandle, EXPHEAP_GROUP_ID_NEW);
    return MEMAllocFromExpHeap(mHeapHandle, size);
}

template <typename T> void DbgPrintBase<T>::operator delete(void* ptr) {
    MEMFreeToExpHeap(mHeapHandle, ptr);
}

template class DbgPrintBase<char>;
template class DbgPrintBase<wchar_t>;

} // namespace db
} // namespace nw4r
