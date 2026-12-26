/* LoadHdrIFFCB__18ApeCollisionDefMgrRQ23IFF7CReaderPv -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header chunk of a collision definition, hands it to the object being
 * loaded and allocates the data of its shape: the extents of a box, or a counted
 * list of values.
 */

typedef unsigned int u32;
typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct CReader CReader;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef struct CollisionDefHeader {
    u32 nameHash;                           /* 0x00 */
    u32 animHash;                           /* 0x04 */
    char name[31];                          /* 0x08 */
    Float3 xBasis;                          /* 0x28 */
    Float3 yBasis;                          /* 0x34 */
    Float3 zBasis;                          /* 0x40 */
    Float3 position;                        /* 0x4C */
    float mass;                             /* 0x58 */
    unsigned char type;                     /* 0x5C */
    unsigned char shape;                    /* 0x5D */
    Float3 boxExtents;                      /* 0x60 */
    u32 dataCount;                          /* 0x6C */
    float *data;                            /* 0x70 */
} CollisionDefHeader;

typedef struct ApeCollisionDef {
    char pad_00[0x40];
    char name[0x20];                        /* 0x40 */
    u32 nameHash;                           /* 0x60 */
    u32 animHash;                           /* 0x64 */
    char pad_68[8];
    AVec3 transform[4];                    /* 0x70 */
    char pad_B0[4];
    float mass;                             /* 0xB4 */
    void *shapeData;                        /* 0xB8 */
    unsigned char shape;                    /* 0xBC */
    unsigned char type;                     /* 0xBD */
} ApeCollisionDef;

extern void *memset(void *dst, int value, u32 size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRA31_cPCc(CReader *reader, char (*value)[31], const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(CReader *reader, Float3 *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern ApeCollisionDef *ApeBaseObjCast__H1Z15ApeCollisionDef_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__15ApeCollisionDefRQ33IFF12CollisionDef6Header(ApeCollisionDef *self, CollisionDefHeader *header);
extern const char D_FE_001343A0[];
extern const char D_FE_00134460[];
extern const char D_FE_00134398[];
extern const char D_FE_001343C0[];
extern const char D_FE_00134A30[];
extern const char D_FE_001343C8[];
extern const char D_FE_001343D0[];
extern const char D_FE_00134A38[];
extern const char D_FE_00134690[];
extern const char D_FE_00134A40[];
extern const char D_FE_00134A48[];
extern const char D_FE_00134A58[];
extern const char D_FE_00134A78[];

static __inline__ void SetFloat3(Float3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

int LoadHdrIFFCB__18ApeCollisionDefMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    CollisionDefHeader header;
    unsigned char version;
    ApeCollisionDef *self;

    memset(&header, 0, sizeof(header));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_001343A0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.animHash, D_FE_00134460);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_00134398);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.xBasis, D_FE_001343C0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.yBasis, D_FE_00134A30);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.zBasis, D_FE_001343C8);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.position, D_FE_001343D0);
    Read__Q23IFF7CReaderRfPCc(reader, &header.mass, D_FE_00134A38);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.type, D_FE_00134690);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.shape, D_FE_00134A40);
    switch (header.shape) {
    case 1:
        Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.boxExtents, D_FE_00134A48);
        break;
    case 6:
        Read__Q23IFF7CReaderRUiPCc(reader, &header.dataCount, D_FE_00134A58);
        break;
    }
    self = ApeBaseObjCast__H1Z15ApeCollisionDef_Pv15ApeEBaseObjType_PX01(parent, 0x16);
    Serialize__15ApeCollisionDefRQ33IFF12CollisionDef6Header(self, &header);
    switch (self->shape) {
    case 1: {
        Float3 *extents = _Alloc__6ApeMemUi10ApeMemPooli(16, 0, 16);

        SetFloat3(extents, header.boxExtents.x, header.boxExtents.y, header.boxExtents.z);
        self->shapeData = extents;
        break;
    }
    case 6: {
        float *data = _Alloc__6ApeMemUi10ApeMemPooli((header.dataCount + 1) * sizeof(float), 0, 16);
        u32 i;

        for (i = 0; i < header.dataCount; i++)
            Read__Q23IFF7CReaderRfPCc(reader, &data[i + 1], D_FE_00134A78);
        data[0] = header.dataCount;
        self->shapeData = data;
        break;
    }
    }
    return 1;
}
