/* LoadHdrIFFCB__15ApeCameraDefMgrRQ23IFF7CReaderPv -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for the camera definition header: reads the header
 * fields from the reader into a local record, then passes it to the
 * camera definition for serialisation.
 *
 * Adapted from rac-sac-decomp src/levels/shared/LoadHdrIFFCB__14ApePointDefMgrRQ23IFF7CReaderPv.c.
 */

struct CReader;
struct ApeCameraDef;

struct IFFFloat3
{
    float v[3];                             /* 0x00 */
};

struct CameraDefHeader
{
    struct IFFFloat3 xBasis;                /* 0x00 */
    struct IFFFloat3 zBasis;                /* 0x0C */
    struct IFFFloat3 pos;                   /* 0x18 */
    float fov;                              /* 0x24 */
    unsigned int nameHash;                  /* 0x28 */
    unsigned int animHash;                  /* 0x2C */
    char name[31];                          /* 0x30 */
};

extern void *memset(void *s, int c, unsigned int n);
extern void Read__Q23IFF7CReaderRUcPCc(struct CReader *self, unsigned char *value, const char *label);
extern int Read__Q23IFF7CReaderRUiPCc(struct CReader *self, unsigned int *value, const char *label);
extern int Read__Q23IFF7CReaderRA31_cPCc(struct CReader *self, char (*value)[31], const char *label);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(struct CReader *self, struct IFFFloat3 *value, const char *label);
extern int Read__Q23IFF7CReaderRfPCc(struct CReader *self, float *value, const char *label);
extern struct ApeCameraDef *ApeBaseObjCast__H1Z12ApeCameraDef_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__12ApeCameraDefRQ33IFF9CameraDef6Header(struct ApeCameraDef *self, struct CameraDefHeader *header);
extern const char D_FE_001343C0[];
extern const char D_FE_001343C8[];
extern const char D_FE_001349C8[];
extern const char D_FE_001349D0[];
extern const char D_FE_001343A0[];
extern const char D_FE_00134460[];
extern const char D_FE_00134398[];

int LoadHdrIFFCB__15ApeCameraDefMgrRQ23IFF7CReaderPv(struct CReader *reader, void *userdata)
{
    struct CameraDefHeader header;
    unsigned char version;

    memset(&header, 0, sizeof(header));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.xBasis, D_FE_001343C0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.zBasis, D_FE_001343C8);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.pos, D_FE_001349C8);
    Read__Q23IFF7CReaderRfPCc(reader, &header.fov, D_FE_001349D0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_001343A0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.animHash, D_FE_00134460);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_00134398);
    Serialize__12ApeCameraDefRQ33IFF9CameraDef6Header(ApeBaseObjCast__H1Z12ApeCameraDef_Pv15ApeEBaseObjType_PX01(userdata, 0x14), &header);
    return 1;
}
