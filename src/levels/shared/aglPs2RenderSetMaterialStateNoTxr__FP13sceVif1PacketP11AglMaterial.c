/* aglPs2RenderSetMaterialStateNoTxr__FP13sceVif1PacketP11AglMaterial -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the blend and test registers of a material without texture to a packet.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet sceVif1Packet;

typedef union {
    unsigned long long d[2];
    u128 q;
} GifTag;

extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);
extern void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flags);
extern void sceVif1PkOpenGifTag(sceVif1Packet *packet, u128 tag);
extern void sceVif1PkAddGsAD(sceVif1Packet *packet, int addr, unsigned long long data);
extern void sceVif1PkCloseGifTag(sceVif1Packet *packet);
extern void sceVif1PkCloseDirectCode(sceVif1Packet *packet);

typedef struct {
    unsigned long long unk_00;
    unsigned long long unk_08;
    unsigned long long alpha;    /* 0x10 */
    unsigned long long unk_18;
    unsigned long long test;     /* 0x20 */
    unsigned long long unk_28;
} RenderState;

typedef struct {
    char pad_00[0x58];
    RenderState renderState;     /* 0x58 */
} AglMaterial;

static __inline__ RenderState *GetState(AglMaterial *m)
{
    return &m->renderState;
}

void aglPs2RenderSetMaterialStateNoTxr__FP13sceVif1PacketP11AglMaterial(sceVif1Packet *packet, AglMaterial *material)
{
    GifTag tag;
    RenderState state;

    tag.d[0] = 0x1000000000008000LL;
    tag.d[1] = 0xE;
    sceVif1PkCnt(packet, 0);
    sceVif1PkAddCode(packet, 0x13000000);
    sceVif1PkAddCode(packet, 0);
    sceVif1PkAlign(packet, 2, 3);
    sceVif1PkOpenDirectCode(packet, 0);
    sceVif1PkOpenGifTag(packet, tag.q);
    sceVif1PkAddGsAD(packet, 0x1A, 0);
    sceVif1PkAddGsAD(packet, 0x1B, 0x4C);
    state = *GetState(material);
    sceVif1PkAddGsAD(packet, 0x42, state.alpha);
    sceVif1PkAddGsAD(packet, 0x47, state.test);
    sceVif1PkCloseGifTag(packet);
    sceVif1PkCloseDirectCode(packet);
    sceVif1PkAddCode(packet, 0x13000000);
}
