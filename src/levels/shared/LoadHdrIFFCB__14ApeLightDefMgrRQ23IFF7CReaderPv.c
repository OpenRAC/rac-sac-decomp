/* LoadHdrIFFCB__14ApeLightDefMgrRQ23IFF7CReaderPv -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header chunk of a light definition and hands it to the object being
 * loaded.  Version 2 added the light model, which selects how the attenuation
 * is described.
 */

typedef unsigned int u32;
typedef struct CReader CReader;
typedef struct ApeLightDef ApeLightDef;

typedef struct IffRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} IffRGBA;

typedef struct LightDefHeader {
    unsigned char type;                     /* 0x00 */
    unsigned char lightModel;               /* 0x01 */
    u32 lightGroup;                         /* 0x04 */
    IffRGBA colour;                         /* 0x08 */
    float intensity;                        /* 0x0C */
    float atten[3];                         /* 0x10 */
    u32 nameHash;                           /* 0x1C */
    u32 animHash;                           /* 0x20 */
    char name[31];                          /* 0x24 */
    float radius;                           /* 0x44 */
} LightDefHeader;

extern void *memset(void *dst, int value, u32 size);
extern int Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern int Read__Q23IFF7CReaderRA31_cPCc(CReader *reader, char (*value)[31], const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(CReader *reader, IffRGBA *value, const char *name);
extern ApeLightDef *ApeBaseObjCast__H1Z11ApeLightDef_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Serialize__11ApeLightDefRQ33IFF8LightDef6Header(ApeLightDef *self, const LightDefHeader *header);
extern const char D_FE_00134688[];
extern const char D_FE_00134690[];
extern const char D_FE_00134698[];
extern const char D_FE_001346A0[];
extern const char D_FE_001346B0[];
extern const char D_FE_001346D0[];
extern const char D_FE_001346E8[];
extern const char D_FE_00134708[];
extern const char D_FE_00134710[];
extern const char D_FE_00134720[];
extern const char D_FE_00134738[];
extern const char D_FE_00134470[];
extern const char D_FE_001343A0[];
extern const char D_FE_00134460[];
extern const char D_FE_00134398[];

/* Reads the fields of the header, whose layout depends on the version. */
static __inline__ void ReadHeader(LightDefHeader *self, CReader *reader)
{
    unsigned char version = 2;

    Read__Q23IFF7CReaderRUcPCc(reader, &version, D_FE_00134688);
    if (version < 2) {
        Read__Q23IFF7CReaderRUcPCc(reader, &self->type, D_FE_00134690);
        Read__Q23IFF7CReaderRUiPCc(reader, &self->lightGroup, D_FE_00134470);
        Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &self->colour, D_FE_00134698);
        Read__Q23IFF7CReaderRfPCc(reader, &self->intensity, D_FE_001346A0);
        Read__Q23IFF7CReaderRfPCc(reader, &self->atten[0], D_FE_001346B0);
        Read__Q23IFF7CReaderRfPCc(reader, &self->atten[1], D_FE_001346D0);
        Read__Q23IFF7CReaderRfPCc(reader, &self->atten[2], D_FE_001346E8);
        Read__Q23IFF7CReaderRUiPCc(reader, &self->nameHash, D_FE_001343A0);
        Read__Q23IFF7CReaderRUiPCc(reader, &self->animHash, D_FE_00134460);
        Read__Q23IFF7CReaderRA31_cPCc(reader, &self->name, D_FE_00134398);
        Read__Q23IFF7CReaderRfPCc(reader, &self->radius, D_FE_00134708);
    } else {
        Read__Q23IFF7CReaderRUcPCc(reader, &self->type, D_FE_00134690);
        Read__Q23IFF7CReaderRUcPCc(reader, &self->lightModel, D_FE_00134710);
        Read__Q23IFF7CReaderRUiPCc(reader, &self->lightGroup, D_FE_00134470);
        Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &self->colour, D_FE_00134698);
        Read__Q23IFF7CReaderRfPCc(reader, &self->intensity, D_FE_001346A0);
        if (self->lightModel == 0) {
            Read__Q23IFF7CReaderRfPCc(reader, &self->atten[0], D_FE_001346B0);
            Read__Q23IFF7CReaderRfPCc(reader, &self->atten[1], D_FE_001346D0);
            Read__Q23IFF7CReaderRfPCc(reader, &self->atten[2], D_FE_001346E8);
        } else {
            Read__Q23IFF7CReaderRfPCc(reader, &self->atten[0], D_FE_00134720);
            Read__Q23IFF7CReaderRfPCc(reader, &self->atten[1], D_FE_00134738);
        }
        Read__Q23IFF7CReaderRUiPCc(reader, &self->nameHash, D_FE_001343A0);
        Read__Q23IFF7CReaderRUiPCc(reader, &self->animHash, D_FE_00134460);
        Read__Q23IFF7CReaderRA31_cPCc(reader, &self->name, D_FE_00134398);
        Read__Q23IFF7CReaderRfPCc(reader, &self->radius, D_FE_00134708);
    }
}

int LoadHdrIFFCB__14ApeLightDefMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    LightDefHeader header;

    memset(&header, 0, sizeof(LightDefHeader));
    ReadHeader(&header, reader);
    Serialize__11ApeLightDefRQ33IFF8LightDef6Header(
        ApeBaseObjCast__H1Z11ApeLightDef_Pv15ApeEBaseObjType_PX01(parent, 0x12), &header);
    return 1;
}
