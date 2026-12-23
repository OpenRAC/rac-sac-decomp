/* aglPs2RenderSetState__FP13sceVif1PacketR14AglRenderStateP10AglTextureT2 -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the blend and test registers of a render state and the registers of
 * one or two textures to a packet as one block of register writes.
 */

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AglRenderState {
    char pad_00[0x10];
    union {                          /* 0x10 */
        unsigned long long alpha;
        unsigned short part[4];      /* the last one is the second pass */
    } blend;
    char pad_18[8];
    unsigned long long test;         /* 0x20 */
} AglRenderState;

typedef struct TextureRegs {
    unsigned long long clamp;        /* 0x00 */
    unsigned long long tex0;         /* 0x08 */
    unsigned long long tex1;         /* 0x10 */
    unsigned long long miptbp;       /* 0x18 */
} TextureRegs;

typedef struct AglTexture {
    char pad_00[0x38];
    TextureRegs regs;                /* 0x38 */
} AglTexture;

extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);
extern void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flags);
extern void sceVif1PkCloseDirectCode(sceVif1Packet *packet);
extern void sceVif1PkOpenGifTag(sceVif1Packet *packet, u_long128 tag);
extern void sceVif1PkCloseGifTag(sceVif1Packet *packet);
extern void sceVif1PkAddGsAD(sceVif1Packet *packet, int addr, unsigned long long data);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);

void aglPs2RenderSetState__FP13sceVif1PacketR14AglRenderStateP10AglTextureT2(
    sceVif1Packet *packet, AglRenderState *state, AglTexture *texture, AglTexture *texture2)
{
    unsigned long long tag[2] __attribute__((aligned(16)));
    TextureRegs *regs = &texture->regs;

    tag[0] = 0x1000000000008000ULL;
    tag[1] = 0xE;

    sceVif1PkCnt(packet, 0);
    sceVif1PkAlign(packet, 2, 3);
    sceVif1PkOpenDirectCode(packet, 0);
    sceVif1PkOpenGifTag(packet, *(u_long128 *)tag);

    sceVif1PkAddGsAD(packet, 0x3F, 1);
    sceVif1PkAddGsAD(packet, 0x1A, 0);
    sceVif1PkAddGsAD(packet, 0x1B, 0x5C);
    sceVif1PkAddGsAD(packet, 0x42, state->blend.alpha);
    sceVif1PkAddGsAD(packet, 0x47, state->test);
    sceVif1PkAddGsAD(packet, 0x08, regs->clamp);
    sceVif1PkAddGsAD(packet, 0x06, regs->tex0);
    sceVif1PkAddGsAD(packet, 0x14, regs->tex1);
    sceVif1PkAddGsAD(packet, 0x34, regs->miptbp);

    if (texture2 != 0) {
        TextureRegs *regs = &texture2->regs;

        sceVif1PkAddGsAD(packet, 0x43, state->blend.part[3]);
        sceVif1PkAddGsAD(packet, 0x48, state->test);
        sceVif1PkAddGsAD(packet, 0x09, regs->clamp);
        sceVif1PkAddGsAD(packet, 0x07, regs->tex0);
        sceVif1PkAddGsAD(packet, 0x15, regs->tex1);
        sceVif1PkAddGsAD(packet, 0x35, regs->miptbp);
    }

    sceVif1PkCloseGifTag(packet);
    sceVif1PkCloseDirectCode(packet);
    sceVif1PkAddCode(packet, 0x13000000);
}
