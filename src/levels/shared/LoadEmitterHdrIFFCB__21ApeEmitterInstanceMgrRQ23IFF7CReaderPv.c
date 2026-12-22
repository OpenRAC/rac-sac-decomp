/* LoadEmitterHdrIFFCB__21ApeEmitterInstanceMgrRQ23IFF7CReaderPv -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header chunk of an instance -- placement, name, links to its
 * definition and parent, visibility and lighting groups -- and hands it to the
 * object being loaded.  The fog group exists from version 1 on.
 */

typedef unsigned int u32;
typedef struct CReader CReader;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef struct InstanceHeader {
    Float3 xBasis;                          /* 0x00 */
    Float3 zBasis;                          /* 0x0C */
    Float3 position;                        /* 0x18 */
    Float3 scale;                           /* 0x24 */
    u32 flags;                              /* 0x30 */
    u32 nameHash;                           /* 0x34 */
    u32 animHash;                           /* 0x38 */
    char name[31];                          /* 0x3C */
    u32 defHash;                            /* 0x5C */
    u32 parentHash;                         /* 0x60 */
    u32 parentPartHash;                     /* 0x64 */
    u32 pvsHash;                            /* 0x68 */
    u32 lightGroup;                         /* 0x6C */
    unsigned char pad_70;                   /* 0x70 */
    signed char sortOffset;                 /* 0x71 */
    unsigned char fogGroup;                 /* 0x72 */
} InstanceHeader;

extern void *memset(void *dst, int value, u32 size);
extern int Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRScPCc(CReader *reader, signed char *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(CReader *reader, Float3 *value, const char *name);
extern int Read__Q23IFF7CReaderRA31_cPCc(CReader *reader, char (*value)[31], const char *name);
extern void *ApeBaseObjCast__H1Z18ApeEmitterInstance_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__18ApeEmitterInstanceRQ33IFF15EmitterInstance6Header(void *self, const InstanceHeader *header);
extern const char D_FE_00134340[];
extern const char D_FE_001343C0[];
extern const char D_FE_001343C8[];
extern const char D_FE_001343D0[];
extern const char D_FE_00134A88[];
extern const char D_FE_001348F8[];
extern const char D_FE_001343A0[];
extern const char D_FE_00134460[];
extern const char D_FE_00134398[];
extern const char D_FE_00134A90[];
extern const char D_FE_00134A98[];
extern const char D_FE_00134AA8[];
extern const char D_FE_00134AB8[];
extern const char D_FE_00134470[];
extern const char D_FE_00134AC0[];
extern const char D_FE_00134AD0[];

static __inline__ void ClearHeader(InstanceHeader *header)
{
    memset(header, 0, sizeof(InstanceHeader));
}

static __inline__ void ReadHeaderFields(CReader *reader, InstanceHeader *header)
{
    unsigned char version;

    version = 1;
    Read__Q23IFF7CReaderRUcPCc(reader, &version, D_FE_00134340);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header->xBasis, D_FE_001343C0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header->zBasis, D_FE_001343C8);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header->position, D_FE_001343D0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header->scale, D_FE_00134A88);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->flags, D_FE_001348F8);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->nameHash, D_FE_001343A0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->animHash, D_FE_00134460);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &header->name, D_FE_00134398);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->defHash, D_FE_00134A90);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->parentHash, D_FE_00134A98);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->parentPartHash, D_FE_00134AA8);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->pvsHash, D_FE_00134AB8);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->lightGroup, D_FE_00134470);
    Read__Q23IFF7CReaderRScPCc(reader, &header->sortOffset, D_FE_00134AC0);
    if (version != 0) Read__Q23IFF7CReaderRUcPCc(reader, &header->fogGroup, D_FE_00134AD0);
}

/* The chunk starts with an unnamed byte that is not kept. */
static __inline__ void ReadInstanceHeader(CReader *reader, InstanceHeader *header)
{
    unsigned char marker;

    ClearHeader(header);
    Read__Q23IFF7CReaderRUcPCc(reader, &marker, 0);
    ReadHeaderFields(reader, header);
}

int LoadEmitterHdrIFFCB__21ApeEmitterInstanceMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    InstanceHeader header;

    ClearHeader(&header);
    ReadInstanceHeader(reader, &header);
    Serialize__18ApeEmitterInstanceRQ33IFF15EmitterInstance6Header(ApeBaseObjCast__H1Z18ApeEmitterInstance_Pv15ApeEBaseObjType_PX01(parent, 8), &header);
    return 1;
}
