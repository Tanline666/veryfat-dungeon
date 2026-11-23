#ifndef NW4R_LYT_ARC_RESOURCE_ACCESSOR_H
#define NW4R_LYT_ARC_RESOURCE_ACCESSOR_H
#include <nw4r/types_nw4r.h>

#include <nw4r/lyt/resourceAccessor.h>
#include <nw4r/ut.h>

#include <revolution/ARC.h>

namespace nw4r {
namespace lyt {

/******************************************************************************
 *
 * FontRefLink
 *
 ******************************************************************************/
class FontRefLink {
public:
    FontRefLink();

    void Set(const char* name, ut::Font* pFont);

    const char* GetFontName() const {
        return mFontName;
    }

    ut::Font* GetFont() const {
        return mpFont;
    }

public:
    NW4R_UT_LINKLIST_NODE_DECL(); // at 0x0

public:
    static const int FONTNAMEBUF_MAX = 128;

protected:
    char mFontName[FONTNAMEBUF_MAX]; // at 0x8
    ut::Font* mpFont;                // at 0x88
};

NW4R_UT_LINKLIST_TYPEDEF_DECL(FontRefLink);

/******************************************************************************
 *
 * ArcResourceAccessor
 *
 ******************************************************************************/
class ArcResourceAccessor : public ResourceAccessor {
public:
    static const u32 RES_TYPE_NAME = 0;
    static const u32 RES_TYPE_ANIMATION = FOURCC('a', 'n', 'i', 'm');
    static const u32 RES_TYPE_LAYOUT = FOURCC('b', 'l', 'y', 't');
    static const u32 RES_TYPE_FONT = FOURCC('f', 'o', 'n', 't');
    static const u32 RES_TYPE_TEXTURE = FOURCC('t', 'i', 'm', 'g');

public:
    ArcResourceAccessor();

    virtual void* GetResource(u32 type, const char* pName,
                              u32* pSize); // at 0xC

    virtual ut::Font* GetFont(const char* pName); // at 0x10

    bool Attach(void* archiveStart, const char* resourceRootDirectory);

    bool IsAttached() const {
        return mArcBuf != NULL;
    }

protected:
    static const int ROOTPATH_MAX = 128;

protected:
    ARCHandle mArcHandle;           // at 0x4
    void* mArcBuf;                  // at 0x20
    FontRefLinkList mFontList;      // at 0x24
    char mResRootDir[ROOTPATH_MAX]; // at 0x30
};

class MultiArcResourceAccessor;

class ArcResourceLink {
    friend class MultiArcResourceAccessor;

public:
    static const int ROOTPATH_MAX = 128;

public:
    ArcResourceLink() {}
    bool Set(void* archiveStart, const char* resourceRootDirectory);
    const void* GetArchiveDataStart() const;
    const char* GetResRootDir() const {
        return mResRootDir;
    }

protected:
    ARCHandle* GetArcHandle() {
        return &mArcHandle;
    }

public:
    NW4R_UT_LINKLIST_NODE_DECL(); //!< // at 0x0

protected:
    ARCHandle mArcHandle;           //!< // at 0x8
    char mResRootDir[ROOTPATH_MAX]; //!< // at 0x24
};

NW4R_UT_LINKLIST_TYPEDEF_DECL(ArcResourceLink);

class MultiArcResourceAccessor : public ResourceAccessor {
public:
    /**
     * @~english @brief Constructor
     * @~japanese @brief コンストラクタ
     */
    MultiArcResourceAccessor();
    virtual ~MultiArcResourceAccessor(); //!< // at 0x8

    virtual void* GetResource(u32 resType, const char* name,
                              u32* pSize = 0); //!< // at 0xC

    virtual ut::Font* GetFont(const char* name); //!< // at 0x10

    void Attach(ArcResourceLink* pLink);
    void DetachAll();
    void RegistFont(FontRefLink* pLink);

protected:
    ArcResourceLinkList mArcList; //!< // at 0x4
    FontRefLinkList mFontList;    //!< // at 0x10
};

} // namespace lyt
} // namespace nw4r

#endif
