/* LoadRegionIFFCB__9ApePVSMgrRQ23IFF7CReaderPv -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the chunk of one visibility region and adds the region to the current set.
 * The name and its hash exist from version 1 on.
 */

typedef unsigned int u32;
typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApeAABox {
    AVec3 min;                              /* 0x00 */
    AVec3 max;                              /* 0x10 */
} ApeAABox;

typedef struct ApePVSRegion {
    unsigned char regionID;                 /* 0x00 */
    unsigned char regionSet;                /* 0x01 */
    u32 visRegionsMask;                     /* 0x04 */
    ApeAABox box;                           /* 0x10 */
    char name[32];                          /* 0x30 */
    u32 nameHash;                           /* 0x50 */
    struct ApeLightSet *lightSet;           /* 0x54 */
} ApePVSRegion;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef struct Float4 {
    float x, y, z, w;
} Float4;

/* A region as the file stores it. */
typedef struct RegionHeader {
    unsigned char regionID;                 /* 0x00 */
    u32 visRegionsMask;                     /* 0x04 */
    Float3 minPoint;                        /* 0x08 */
    Float3 maxPoint;                        /* 0x14 */
    Float4 rotation;                        /* 0x20 */
    char name[31];                          /* 0x30 */
    u32 nameHash;                           /* 0x50 */
} RegionHeader;

typedef struct CReader CReader;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;              /* 0x10 */
    unsigned char firstRegion;              /* 0x11 */
    unsigned char regionSet;                /* 0x12 */
} ApePVS;

typedef struct ApeWorldGlobals {
    char pad_00[0x24];
    ApePVS *pvs;                            /* 0x24 */
} ApeWorldGlobals;

extern ApeWorldGlobals _8ApeWorld$s_Globals;
extern void *memset(void *dst, int value, u32 size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(CReader *reader, Float3 *value, const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF6Float4PCc(CReader *reader, Float4 *value, const char *name);
extern int Read__Q23IFF7CReaderRA31_cPCc(CReader *reader, char (*value)[31], const char *name);
extern ApePVSRegion *AllocRegion__6ApePVS(ApePVS *self);
extern void Serialize__12ApePVSRegionRQ33IFF3PVS6Region(ApePVSRegion *self, const RegionHeader *header);
extern const char D_FE_00134340[];
extern const char D_FE_00134348[];
extern const char D_FE_00134358[];
extern const char D_FE_00134368[];
extern const char D_FE_00134378[];
extern const char D_FE_00134388[];
extern const char D_FE_00134398[];
extern const char D_FE_001343A0[];

int LoadRegionIFFCB__9ApePVSMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    RegionHeader header;
    unsigned char version;
    unsigned char first;
    ApePVSRegion *region;

    memset(&header, 0, sizeof(RegionHeader));
    version = 1;
    Read__Q23IFF7CReaderRUcPCc(reader, &version, D_FE_00134340);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.regionID, D_FE_00134348);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.visRegionsMask, D_FE_00134358);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.minPoint, D_FE_00134368);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.maxPoint, D_FE_00134378);
    Read__Q23IFF7CReaderRQ23IFF6Float4PCc(reader, &header.rotation, D_FE_00134388);
    if (version >= 1) {
        Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_00134398);
        Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_001343A0);
    }
    first = _8ApeWorld$s_Globals.pvs->firstRegion;
    if (first != 0) {
        header.regionID = first + header.regionID;
        header.visRegionsMask <<= first;
    }
    header.visRegionsMask |= 1 << header.regionID;
    region = AllocRegion__6ApePVS(_8ApeWorld$s_Globals.pvs);
    region->regionSet = _8ApeWorld$s_Globals.pvs->regionSet;
    Serialize__12ApePVSRegionRQ33IFF3PVS6Region(region, &header);
    return 1;
}
