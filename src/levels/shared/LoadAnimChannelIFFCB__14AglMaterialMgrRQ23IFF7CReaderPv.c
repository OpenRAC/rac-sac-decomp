/* LoadAnimChannelIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one texture animation channel of a material and hands it to the
 * material's animation object, which is created on first use.
 * Adapted from rac-sac-decomp src/levels/shared/LoadHdrIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv.c.
 */

typedef unsigned int u32;
typedef struct CReader CReader;
typedef struct AglMaterialAnim AglMaterialAnim;

typedef struct AnimChannel {
    float speed;
    float steps;
    float limit;
    float delayMin;
    float delayMax;
    float playTime;
    float uOffset;
    float vOffset;
    unsigned char mode;
    unsigned char channel;
    unsigned char flags;
} AnimChannel;

typedef struct AglMaterial {
    char pad_00[0x90];
    AglMaterialAnim *anim;      /* 0x90 */
} AglMaterial;

extern void *memset(void *dst, int value, u32 size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern AglMaterial *ApeBaseObjCast__H1Z11AglMaterial_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglMaterialAnim *__15AglMaterialAnim(void *self);
extern void Serialize__15AglMaterialAnimRQ33IFF8Material11AnimChannel(AglMaterialAnim *self, const AnimChannel *channel);
extern const char D_FE_00128888[];
extern const char D_FE_00128920[];
extern const char D_FE_00128928[];
extern const char D_FE_00128930[];
extern const char D_FE_00128938[];
extern const char D_FE_00128948[];
extern const char D_FE_00128958[];
extern const char D_FE_00128968[];
extern const char D_FE_00128970[];
extern const char D_FE_00128978[];
extern const char D_FE_00128980[];

int LoadAnimChannelIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    AnimChannel header;
    unsigned char version;
    AglMaterial *material;

    memset(&header, 0, sizeof(AnimChannel));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRfPCc(reader, &header.speed, D_FE_00128920);
    Read__Q23IFF7CReaderRfPCc(reader, &header.steps, D_FE_00128928);
    Read__Q23IFF7CReaderRfPCc(reader, &header.limit, D_FE_00128930);
    Read__Q23IFF7CReaderRfPCc(reader, &header.delayMin, D_FE_00128938);
    Read__Q23IFF7CReaderRfPCc(reader, &header.delayMax, D_FE_00128948);
    Read__Q23IFF7CReaderRfPCc(reader, &header.playTime, D_FE_00128958);
    Read__Q23IFF7CReaderRfPCc(reader, &header.uOffset, D_FE_00128968);
    Read__Q23IFF7CReaderRfPCc(reader, &header.vOffset, D_FE_00128970);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.mode, D_FE_00128978);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.channel, D_FE_00128980);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.flags, D_FE_00128888);
    material = ApeBaseObjCast__H1Z11AglMaterial_Pv15ApeEBaseObjType_PX01(parent, 4);
    if (material->anim == 0) {
        material->anim = __15AglMaterialAnim(_Alloc__6ApeMemUi10ApeMemPooli(0x98, 0, 16));
    }
    Serialize__15AglMaterialAnimRQ33IFF8Material11AnimChannel(material->anim, &header);
    return 1;
}
