#include <nw4r/lyt.h>

#include <revolution/GX.h>
#include <revolution/TPL.h>

namespace nw4r {
namespace lyt {

void TexMap::Get(GXTexObj* pTexObj) const {
    NW4R_NULL_ASSERT(pTexObj, 41);

    if (detail::IsCITexelFormat(GetTexelFormat())) {
        u32 tlutName = GXGetTexObjTlut(pTexObj);

        GXInitTexObjCI(pTexObj, GetImage(), GetWidth(), GetHeight(),
                       GXCITexFmt(GetTexelFormat()), GetWrapModeS(),
                       GetWrapModeT(), IsMipMap(), tlutName);
    } else {
        GXInitTexObj(pTexObj, GetImage(), GetWidth(), GetHeight(),
                     GetTexelFormat(), GetWrapModeS(), GetWrapModeT(),
                     IsMipMap());
    }

    GXInitTexObjLOD(pTexObj, GetMinFilter(), GetMagFilter(), GetMinLOD(),
                    GetMaxLOD(), GetLODBias(), IsBiasClampEnable(),
                    IsEdgeLODEnable(), GetAnisotropy());
}

void TexMap::Get(GXTlutObj* pTLUTObj) const {
    NW4R_NULL_ASSERT(pTLUTObj, 87);

    GXInitTlutObj(pTLUTObj, GetPalette(), GetPaletteFormat(),
                  GetPaletteEntryNum());
}

void TexMap::Set(const GXTexObj& texObj) {
    {
        void* pImage;
        u16 width;
        u16 height;
        GXTexFmt format;
        GXTexWrapMode wrapS;
        GXTexWrapMode wrapT;
        GXBool mipmap;

        GXGetTexObjAll(&texObj, &pImage, &width, &height, &format, &wrapS,
                       &wrapT, &mipmap);

        SetImage(pImage);
        SetSize(width, height);
        SetTexelFormat(format);
        SetWrapMode(wrapS, wrapT);
        SetMipMap(mipmap);
    }

    {
        GXTexFilter minFilter;
        GXTexFilter magFilter;
        f32 minLOD;
        f32 maxLOD;
        f32 lodBias;
        GXBool biasClampEnable;
        GXBool edgeLODEnable;
        GXAnisotropy aniso;

        GXGetTexObjLODAll(&texObj, &minFilter, &magFilter, &minLOD, &maxLOD,
                          &lodBias, &biasClampEnable, &edgeLODEnable, &aniso);

        SetFilter(minFilter, magFilter);
        SetLOD(minLOD, maxLOD);
        SetLODBias(lodBias);
        SetBiasClampEnable(biasClampEnable);
        SetEdgeLODEnable(edgeLODEnable);
        SetAnisotropy(aniso);
    }
}

void TexMap::ReplaceImage(const GXTexObj& texObj) {
    void* pImage;
    u16 width;
    u16 height;
    GXTexFmt format;
    GXTexWrapMode wrapS;
    GXTexWrapMode wrapT;
    GXBool mipmap;

    GXGetTexObjAll(&texObj, &pImage, &width, &height, &format, &wrapS, &wrapT,
                   &mipmap);

    SetImage(pImage);
    SetSize(width, height);
    SetTexelFormat(format);
}

void TexMap::ReplaceImage(TPLPalette* pal, u32 id) {
    if (reinterpret_cast<u32>(pal->descriptorArray) < 0x80000000) {
        TPLBind(pal);
    } else {
    }

    ReplaceImage(TPLGet(pal, id));
}

void TexMap::ReplaceImage(const TPLDescriptor* pTPLDesc) {
    const TPLHeader& tplHead = *pTPLDesc->textureHeader;
    SetImage(tplHead.data);
    SetSize(tplHead.width, tplHead.height);
    SetTexelFormat(GXTexFmt(tplHead.format));

    if (const TPLClutHeader* const pTPLCLUTHeader = pTPLDesc->CLUTHeader) {
        SetPalette(pTPLCLUTHeader->data);
        SetPaletteFormat(pTPLCLUTHeader->format);
        SetPaletteEntryNum(pTPLCLUTHeader->numEntries);
    } else {
        SetPalette(0);
        SetPaletteFormat(GXTlutFmt(0));
        SetPaletteEntryNum(0);
    }
}

} // namespace lyt
} // namespace nw4r
