#ifndef EGG_GFXE_CPU_TEXTURE_H
#define EGG_GFXE_CPU_TEXTURE_H
#include <egg/types_egg.h>

#include <egg/gfx/eggResTIMG.h>
#include <egg/prim.h>

#include <revolution/GX.h>

namespace EGG {

class CpuTexture {
public:
    virtual ~CpuTexture();    // at 0x8
    virtual void configure(); // at 0xC

private:
    u16 mWidth;            // at 0x4
    u16 mHeight;           // at 0x6
    u8 mFlags;             // at 0x8
    u8 mFormat;            // at 0x9
    u8 mWrapS;             // at 0xA
    u8 mWrapT;             // at 0xB
    u8 mMinFilter;         // at 0xC
    u8 mMagFilter;         // at 0xD
    void* mpBuffer;        // at 0x10
    void* mpAllocedBuffer; // at 0x14

public:
    enum GraType {
        GRADATION_LINEAR,            // y=x
        GRADATION_QUADRATIC,         // y=x^2
        GRADATION_CUBIC,             // y=x^3
        GRADATION_QUARTIC,           // y=x^4
        GRADATION_QUINTIC,           // y=x^5
        GRADATION_QUADRATIC_EASEOUT, // y=1-(1-x)^2
        GRADATION_QUARTIC_EASEOUT,   // y=1-(1-x)^4
    };

    void getTexObj(GXTexObj* pObj) const;
    void load(GXTexMapID map) const;

    CpuTexture();
    CpuTexture(u16 width, u16 height, GXTexFmt format);

    void alloc();
    void allocWithHeaderDebug(Heap* pHeap);

    ResTIMG* getResTIMG() const;
    u32 getTexBufferSize() const;

    void fillNormalMapSphere();
    void fillGradation(GraType kind, u8 dir, u16 tableStart, u16 tableGoal,
                       const GXColor& c1, const GXColor& c2, bool wrap,
                       bool setAll);

    void setColor(u16 x, u16 y, GXColor color);

    void invalidate() const;
    void flush() const;

    bool checkIsConfigure() const {
        return testFlag(cFlag_Configured);
    }
    bool checkHasHeader() const {
        return testFlag(cFlag_HasHeader);
    }

    void setFlag(u8 flag) {
        mFlags |= flag;
    }
    void clearFlag(u8 flag) {
        mFlags &= ~flag;
    }
    bool testFlag(u8 flag) const {
        return (mFlags & flag) ? true : false;
    }

    u16 getWidth() const {
        return mWidth;
    }
    void setWidth(u16 w) {
        mWidth = w;
    }

    u16 getHeight() const {
        return mHeight;
    }
    void setHeight(u16 h) {
        mHeight = h;
    }

    GXTexFmt getFormat() const {
        return static_cast<GXTexFmt>(mFormat);
    }
    void setFormat(GXTexFmt format) {
        mFormat = format;
    }

    GXTexWrapMode getWrapS() const {
        return static_cast<GXTexWrapMode>(mWrapS);
    }
    void setWrapS(u8 wrap) {
        mWrapS = wrap;
    }

    GXTexWrapMode getWrapT() const {
        return static_cast<GXTexWrapMode>(mWrapT);
    }
    void setWrapT(u8 wrap) {
        mWrapT = wrap;
    }

    GXTexFilter getMinFilter() const {
        return static_cast<GXTexFilter>(mMinFilter);
    }
    void setMinFilter(u8 filter) {
        mMinFilter = filter;
    }

    GXTexFilter getMagFilter() const {
        return static_cast<GXTexFilter>(mMagFilter);
    }
    void setMagFilter(u8 filter) {
        mMagFilter = filter;
    }

    void* getAllocedBuffer() const {
        return mpAllocedBuffer;
    }

    void* getBuffer() const {
        return mpBuffer;
    }
    void setBuffer(void* pBuffer);

private:
    enum {
        cFlag_Configured = 1 << 0,
        cFlag_HasHeader = 1 << 1,
    };

private:
    void syncHeader() const;

    ResTIMG* getHeader() const {
        // clang-format off
        return reinterpret_cast<ResTIMG*>(
            reinterpret_cast<u8*>(mpBuffer) - sizeof(ResTIMG));
        // clang-format on
    }
};

} // namespace EGG

#endif
