#ifndef NW4R_DB_DBGPRINTBASE_H
#define NW4R_DB_DBGPRINTBASE_H

#include <nw4r/types_nw4r.h>

#include <nw4r/ut.h>

#include <revolution/MEM.h>

namespace nw4r {
namespace db {
template <typename T> class DbgPrintBase {
public:
    static const u32 DEFAULT_TEXT_COLOR = ut::Color::GRAY;

    static DbgPrintBase<T>* GetInstance();

    static void Initialize(void* buffer, u32 size,
                           ut::Color textColor = DEFAULT_TEXT_COLOR);
    static void Initialize(void* buffer, u32 size, const ut::Font& font,
                           ut::Color textColor = DEFAULT_TEXT_COLOR);

    void SetFont(const ut::Font& font);
    const ut::Font* GetFont() const;

    void SetTextColor(ut::Color color);
    ut::Color GetTextColor() const;

    void SetFontSize(f32 size);
    f32 GetFontSize() const;

    void SetVisible(bool bVisible);
    bool IsVisible() const;

    void Registerf(int x, int y, const T* format, ...);
    void Registerf(int x, int y, int time, const T* format, ...);
    void VRegisterf(int x, int y, int time, const T* format, std::va_list args);
    void Register(int x, int y, int time, const T* string, int length);

    void Registf(int x, int y, const T* format, ...);
    void Registf(int x, int y, int time, const T* format, ...);
    void VRegistf(int x, int y, int time, const T* format, std::va_list args);
    void Regist(int x, int y, int time, const T* string, int length);

    void Reset();

    void Flush();
    void Flush(int x, int y, int w, int h);

private:
    struct DbgText {
        int x;
        int y;
        int time;
        int length;
        NW4R_UT_LIST_LINK_DECL();
        T text[];
    };

private:
    DbgPrintBase(ut::Color textColor, const ut::Font* font = NULL);
    ~DbgPrintBase();

    DbgText* GetFirstText() {
        return reinterpret_cast<DbgText*>(ut::List_GetNext(&mTextList, NULL));
    }
    DbgText* GetNextText(DbgText* dbgText) {
        return reinterpret_cast<DbgText*>(
            ut::List_GetNext(&mTextList, dbgText));
    }

    void Unregister(DbgText* dbgText);

    static void SetBuffer(void* buffer, u32 size);
    static void* ReleaseBuffer();

    static void* operator new(size_t size);
    static void operator delete(void* ptr);

private:
    static const u16 EXPHEAP_GROUP_ID_NEW = 0;
    static const u16 EXPHEAP_GROUP_ID_DBGTEXT = 0;
    static const u32 SIZE_OF_DBGTEXT = sizeof(DbgText);

    static MEMiHeapHead* mHeapHandle;
    static DbgPrintBase<T>* mInstance;

private:
    const ut::Font* mFont; //!< // at 0x0
    ut::List mTextList;    //!< // at 0x4
    ut::Color mTextColor;  //!< // at 0x10
    f32 mFontSize;         //!< // at 0x14
    bool mVisible;         //!< // at 0x18
    u8 padding_[3];        //!< // at 0x19
};

} // namespace db
} // namespace nw4r

#endif
