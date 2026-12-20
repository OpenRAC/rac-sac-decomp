/* LoadHdrIFFCB__14ApePointDefMgrRQ23IFF7CReaderPv -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for the point-definition header: reads the header
 * fields from the reader into a local record, then passes it to the point
 * definition for serialisation.
 */

struct CReader;

struct IFFFloat3
{
    float v[3];                                 /* 0x00 */
};

struct PointDefHeader
{
    unsigned int id;                            /* 0x00 */
    char name[32];                              /* 0x04 */
    struct IFFFloat3 origin;                    /* 0x24 */
    struct IFFFloat3 extent;                    /* 0x30 */
    char pad_3C[0x4];
    unsigned char flag;                         /* 0x40 */
    char pad_41[0xF];
};

extern void *memset(void *s, int c, unsigned int n);
extern unsigned int Read__Q23IFF7CReaderRUcPCc(struct CReader *self, unsigned char *value, const char *label);
extern unsigned int Read__Q23IFF7CReaderRUiPCc(struct CReader *self, unsigned int *value, const char *label);
extern unsigned int Read__Q23IFF7CReaderRA31_cPCc(struct CReader *self, char (*value)[32], const char *label);
extern unsigned int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(struct CReader *self, struct IFFFloat3 *value, const char *label);
extern int *ApeBaseObjCast__H1Z11ApePointDef_Pv15ApeEBaseObjType_PX01(void *p, int type);
extern void Serialize__11ApePointDefRQ33IFF8PointDef6Header(int *self, struct PointDefHeader *hdr);
extern char D_FE_001343A0[];
extern char D_FE_00134398[];
extern char D_FE_00134450[];
extern char D_FE_00134458[];

int LoadHdrIFFCB__14ApePointDefMgrRQ23IFF7CReaderPv(struct CReader *reader, void *userdata)
{
    struct PointDefHeader hdr;

    memset(&hdr, 0, 0x3C);
    Read__Q23IFF7CReaderRUcPCc(reader, &hdr.flag, 0);
    Read__Q23IFF7CReaderRUiPCc(reader, &hdr.id, D_FE_001343A0);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &hdr.name, D_FE_00134398);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &hdr.origin, D_FE_00134450);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &hdr.extent, D_FE_00134458);
    Serialize__11ApePointDefRQ33IFF8PointDef6Header(ApeBaseObjCast__H1Z11ApePointDef_Pv15ApeEBaseObjType_PX01(userdata, 0x15), &hdr);
    return 1;
}
