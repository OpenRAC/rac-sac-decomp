/* LoadHdrIFFCB__16ApeEmitterDefMgrRQ23IFF7CReaderPv -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for the emitter definition header: reads the header
 * fields from the reader into a local record, then passes it to the
 * emitter definition for serialisation.
 *
 * Adapted from rac-sac-decomp src/levels/shared/LoadHdrIFFCB__14ApePointDefMgrRQ23IFF7CReaderPv.c.
 */

struct CReader;
struct ApeEmitterDef;

struct IFFFloat3
{
    float v[3];                             /* 0x00 */
};

struct EmitterDefHeader
{
    struct IFFFloat3 bboxMin;               /* 0x00 */
    struct IFFFloat3 bboxMax;               /* 0x0C */
    unsigned int nameHash;                  /* 0x18 */
    unsigned int animHash;                  /* 0x1C */
    unsigned int lightGroup;                /* 0x20 */
    char name[31];                          /* 0x24 */
};

extern void *memset(void *s, int c, unsigned int n);
extern void Read__Q23IFF7CReaderRUcPCc(struct CReader *self, unsigned char *value, const char *label);
extern int Read__Q23IFF7CReaderRUiPCc(struct CReader *self, unsigned int *value, const char *label);
extern int Read__Q23IFF7CReaderRA31_cPCc(struct CReader *self, char (*value)[31], const char *label);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(struct CReader *self, struct IFFFloat3 *value, const char *label);
extern struct ApeEmitterDef *ApeBaseObjCast__H1Z13ApeEmitterDef_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__13ApeEmitterDefRQ33IFF10EmitterDef6Header(struct ApeEmitterDef *self, struct EmitterDefHeader *header);
extern const char D_FE_00134450[];
extern const char D_FE_00134458[];
extern const char D_FE_001343A0[];
extern const char D_FE_00134460[];
extern const char D_FE_00134470[];
extern const char D_FE_00134398[];

int LoadHdrIFFCB__16ApeEmitterDefMgrRQ23IFF7CReaderPv(struct CReader *reader, void *userdata)
{
    struct EmitterDefHeader header;
    unsigned char version;

    memset(&header, 0, sizeof(header));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.bboxMin, D_FE_00134450);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.bboxMax, D_FE_00134458);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.nameHash, D_FE_001343A0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.animHash, D_FE_00134460);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.lightGroup, D_FE_00134470);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_00134398);
    Serialize__13ApeEmitterDefRQ33IFF10EmitterDef6Header(ApeBaseObjCast__H1Z13ApeEmitterDef_Pv15ApeEBaseObjType_PX01(userdata, 0x13), &header);
    return 1;
}
