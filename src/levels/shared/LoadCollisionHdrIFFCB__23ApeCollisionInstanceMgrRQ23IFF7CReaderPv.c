/* LoadCollisionHdrIFFCB__23ApeCollisionInstanceMgrRQ23IFF7CReaderPv -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for the collision instance header: reads the header
 * fields from the reader into a local record, then passes it to the
 * collision instance for serialisation.
 *
 * Adapted from rac-sac-decomp src/levels/shared/LoadHdrIFFCB__14ApePointDefMgrRQ23IFF7CReaderPv.c.
 */

struct CReader;
struct ApeCollisionInstance;

struct IFFFloat3
{
    float v[3];                             /* 0x00 */
};

struct CollisionInstHeader
{
    unsigned int nameHash;                  /* 0x00 */
    unsigned int animHash;                  /* 0x04 */
    char name[31];                          /* 0x08 */
    unsigned int defHash;                   /* 0x28 */
    struct IFFFloat3 xBasis;                /* 0x2C */
    struct IFFFloat3 yBasis;                /* 0x38 */
    struct IFFFloat3 zBasis;                /* 0x44 */
    struct IFFFloat3 position;              /* 0x50 */
};

extern void *memset(void *s, int c, unsigned int n);
extern void Read__Q23IFF7CReaderRUcPCc(struct CReader *self, unsigned char *value, const char *label);
extern int Read__Q23IFF7CReaderRUiPCc(struct CReader *self, unsigned int *value, const char *label);
extern int Read__Q23IFF7CReaderRA31_cPCc(struct CReader *self, char (*value)[31], const char *label);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(struct CReader *self, struct IFFFloat3 *value, const char *label);
extern struct ApeCollisionInstance *ApeBaseObjCast__H1Z20ApeCollisionInstance_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__20ApeCollisionInstanceRQ33IFF13CollisionInst6Header(struct ApeCollisionInstance *self, struct CollisionInstHeader *header);
extern const char D_FE_001343A0[];
extern const char D_FE_00134460[];
extern const char D_FE_00134398[];
extern const char D_FE_00134A90[];
extern const char D_FE_001343C0[];
extern const char D_FE_00134A30[];
extern const char D_FE_001343C8[];
extern const char D_FE_001343D0[];

int LoadCollisionHdrIFFCB__23ApeCollisionInstanceMgrRQ23IFF7CReaderPv(struct CReader *reader, void *userdata)
{
    struct CollisionInstHeader header;
    unsigned char version;

    memset(&header, 0, sizeof(header));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_001343A0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.animHash, D_FE_00134460);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_00134398);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.defHash, D_FE_00134A90);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.xBasis, D_FE_001343C0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.yBasis, D_FE_00134A30);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.zBasis, D_FE_001343C8);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.position, D_FE_001343D0);
    Serialize__20ApeCollisionInstanceRQ33IFF13CollisionInst6Header(ApeBaseObjCast__H1Z20ApeCollisionInstance_Pv15ApeEBaseObjType_PX01(userdata, 0xB), &header);
    return 1;
}
