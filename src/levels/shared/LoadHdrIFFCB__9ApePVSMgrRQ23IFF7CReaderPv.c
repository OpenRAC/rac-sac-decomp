/* LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header chunk of a group of PVS regions: the group starts after the
 * regions loaded so far, and the number of loaded groups goes up by one.
 */

typedef unsigned int u32;
typedef struct CReader CReader;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;              /* 0x10 */
    unsigned char regionBase;               /* 0x11 */
    unsigned char regionSet;                /* 0x12 */
} ApePVS;

typedef struct ApeWorldGlobals {
    char pad_00[0x24];
    ApePVS *pvs;                            /* 0x24 */
} ApeWorldGlobals;

typedef struct PVSHeader {
    unsigned short numRegions;              /* 0x00 */
} PVSHeader;

extern ApeWorldGlobals _8ApeWorld$s_Globals;
extern const char D_FE_00134330[];
extern void *memset(void *dst, int value, u32 size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUsPCc(CReader *reader, unsigned short *value, const char *name);

/* The chunk starts with an unnamed byte that is not kept. */
static __inline__ void ReadHeader(CReader *reader, PVSHeader *header)
{
    unsigned char marker;

    memset(header, 0, sizeof(PVSHeader));
    Read__Q23IFF7CReaderRUcPCc(reader, &marker, 0);
    Read__Q23IFF7CReaderRUsPCc(reader, &header->numRegions, D_FE_00134330);
}

int LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    PVSHeader header;

    _8ApeWorld$s_Globals.pvs->regionBase = _8ApeWorld$s_Globals.pvs->regionCount;
    ReadHeader(reader, &header);
    _8ApeWorld$s_Globals.pvs->regionSet++;
    return 1;
}
