#include <revolution/DVD.h>

#include <string.h>

#define IS_BCD(x) (((x) / 16 < 10) && ((x) % 16 < 10))

// not in MSL
static u32 strnlen(const char* str, u32 maxlen) {
    u32 i;

    for (i = 0; i < maxlen; i++) {
        if (*str++ == '\0') {
            return i;
        }
    }
    return maxlen;
}

BOOL DVDCompareDiskID(const DVDDiskID* id1, const DVDDiskID* id2) {
#if defined(DEBUG)
    const char *game1, game2;
    const char *company1, company2;
    u8 disk1, disk2;
    u8 ver1, ver2;
    u32 length;
#endif

    DVD_ASSERT(id1, 70, "DVDCompareDiskID(): Specified id1 is NULL\n");
    DVD_ASSERT(id2, 71, "DVDCompareDiskID(): Specified id2 is NULL\n");

#if defined(DEBUG)
    game1 = &id1->game[0];
    game2 = &id2->game[0];
    company1 = &id1->company[0];
    company2 = &id2->company[0];
    disk1 = id1->disk;
    disk2 = id2->disk;
    ver1 = id1->version;
    ver2 = id2->version;

    // clang-format off

    length = strnlen(game1, 4);
    DVD_ASSERT(!length || (length == 4), 84, "DVDCompareDiskID(): Specified game name for id1 is neither NULL nor 4 character long\n");
    DVD_ASSERT(company1, 85, "DVDCompareDiskID(): Specified company name for id1 is NULL\n");
    DVD_ASSERT(company1[1], 86, "DVDCompareDiskID(): Specified company name for id1 is not 2 character long\n");
    DVD_ASSERT((disk1 == 0xFF) || IS_BCD(disk1), 87, "DVDCompareDiskID(): Specified disk number for id1 is neither 0xff nor a BCD number");
    DVD_ASSERT((ver1 == 0xFF) || IS_BCD(ver1), 88, "DVDCompareDiskID(): Specified version number for id1 is neither 0xff nor a BCD number");

    length = strnlen(game2, 4);
    DVD_ASSERT(!length || (length == 4), 91, "DVDCompareDiskID(): Specified game name for id2 is neither NULL nor 4 character long\n");
    DVD_ASSERT(company2, 92, "DVDCompareDiskID(): Specified company name for id2 is NULL\n");
    DVD_ASSERT(company2[1], 93, "DVDCompareDiskID(): Specified company name for id2 is not 2 character long\n");
    DVD_ASSERT((disk2 == 0xFF) || IS_BCD(disk2), 94, "DVDCompareDiskID(): Specified disk number for id2 is neither 0xff nor a BCD number");
    DVD_ASSERT((ver2 == 0xFF) || IS_BCD(ver2), 95, "DVDCompareDiskID(): Specified version number for id2 is neither 0xff nor a BCD number");
    // clang-format on
#endif
    // Compare game name
    if (id1->game[0] != '\0' && id2->game[0] != '\0' &&
        strncmp(id1->game, id2->game, sizeof(id1->game)) != 0) {
        return FALSE;
    }

    // Compare company name
    if (id1->company[0] == '\0' || id2->company[0] == '\0' ||
        strncmp(id1->company, id2->company, sizeof(id1->company)) != 0) {
        return FALSE;
    }

    // Compare disk number
    if (id1->disk != 0xFF && id2->disk != 0xFF && id1->disk != id2->disk) {
        return FALSE;
    }

    // Compare version number
    if (id1->version != 0xFF && id2->version != 0xFF &&
        id1->version != id2->version) {
        return FALSE;
    }

    return TRUE;
}

DVDDiskID* DVDGenerateDiskID(DVDDiskID* id, const char* game,
                             const char* company, u8 disk, u8 version) {

    memset(id, 0, sizeof(DVDDiskID));

    if (game) {
        strncpy(&id->game[0], game, 4);
    }
    if (company) {
        strncpy(&id->company[0], company, 2);
    }

    id->disk = disk;
    id->version = version;

    return id;
}
