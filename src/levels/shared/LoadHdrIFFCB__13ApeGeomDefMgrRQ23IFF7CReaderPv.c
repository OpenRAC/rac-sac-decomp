/* LoadHdrIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header chunk of a geometry definition and hands it to the object
 * being loaded.  Each later version of the format added some fields.
 */

typedef unsigned int u32;
typedef struct CReader CReader;
typedef struct ApeGeomDef ApeGeomDef;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef struct GeomHeader {
    Float3 bboxMin;                         /* 0x00 */
    Float3 bboxMax;                         /* 0x0C */
    u32 nameHash;                           /* 0x18 */
    u32 animHash;                           /* 0x1C */
    u32 lightGroup;                         /* 0x20 */
    char name[31];                          /* 0x24 */
    u32 collisionHash;                      /* 0x44 */
    float nearZFadeRange;                   /* 0x48 */
    float nearZFadeDist;                    /* 0x4C */
    unsigned char shadowType;               /* 0x50 */
    unsigned char shadowExtrusionLength;    /* 0x51 */
} GeomHeader;

extern void *memset(void *dst, int value, u32 size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(CReader *reader, Float3 *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRA31_cPCc(CReader *reader, char (*value)[31], const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern ApeGeomDef *ApeBaseObjCast__H1Z10ApeGeomDef_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__10ApeGeomDefRQ33IFF7GeomDef6Header(ApeGeomDef *self, const GeomHeader *header);
extern const char D_FE_00134340[];
extern const char D_FE_00134398[];
extern const char D_FE_001343A0[];
extern const char D_FE_00134450[];
extern const char D_FE_00134458[];
extern const char D_FE_00134460[];
extern const char D_FE_00134470[];
extern const char D_FE_00134480[];
extern const char D_FE_00134490[];
extern const char D_FE_001344A0[];
extern const char D_FE_001344B0[];
extern const char D_FE_001344C0[];

int LoadHdrIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    GeomHeader header;
    unsigned char version;

    memset(&header, 0, sizeof(GeomHeader));
    header.shadowExtrusionLength = 3;
    version = 4;
    Read__Q23IFF7CReaderRUcPCc(reader, &version, D_FE_00134340);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.bboxMin, D_FE_00134450);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.bboxMax, D_FE_00134458);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_001343A0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.animHash, D_FE_00134460);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.lightGroup, D_FE_00134470);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_00134398);
    if (version >= 1) {
        Read__Q23IFF7CReaderRUiPCc(reader, &header.collisionHash, D_FE_00134480);
    }
    if (version >= 2) {
        Read__Q23IFF7CReaderRfPCc(reader, &header.nearZFadeRange, D_FE_00134490);
        Read__Q23IFF7CReaderRfPCc(reader, &header.nearZFadeDist, D_FE_001344A0);
    }
    if (version >= 3) {
        Read__Q23IFF7CReaderRUcPCc(reader, &header.shadowType, D_FE_001344B0);
    }
    if (version >= 4) {
        Read__Q23IFF7CReaderRUcPCc(reader, &header.shadowExtrusionLength, D_FE_001344C0);
    }
    Serialize__10ApeGeomDefRQ33IFF7GeomDef6Header(ApeBaseObjCast__H1Z10ApeGeomDef_Pv15ApeEBaseObjType_PX01(parent, 0x11), &header);
    return 1;
}
