/* BeginMaterial__Q212Shader_Debug15AglShader_DebugP11AglMaterial -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a debug material: selects the first vector unit program, then sends the
 * fixed blending and depth test registers in one direct GIF packet.
 * Adapted from rac-sac-decomp src/levels/shared/aglPs2ClearVRAM__FRC7ApeRGBA.c.
 */

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet sceVif1Packet;
struct AglShader_Debug;
struct AglMaterial;

typedef struct GifTag {
    u64 lo;                         /* 0x00 */
    u64 hi;                         /* 0x08 */
} GifTag;

/* The render packet lives in the scratchpad. */
#define RENDER_PACKET ((sceVif1Packet *)0x70000010)

#define VIF_NOP        0x00000000
#define VIF_FLUSHA     0x13000000
#define GS_PRMODECONT  0x1A
#define GS_PRMODE      0x1B
#define GS_ALPHA_1     0x42
#define GS_TEST_1      0x47
#define GIF_REG_AD     0xE

#define GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) \
     | ((u64)(flg) << 58) | ((u64)(nreg) << 60))
#define GS_SET_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))
#define GS_SET_TEST(zte, ztst) (((u64)(zte) << 16) | ((u64)(ztst) << 17))

extern void aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(sceVif1Packet *packet, int code);
extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);
extern void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flags);
extern void sceVif1PkOpenGifTag(sceVif1Packet *packet, u128 tag);
extern void sceVif1PkAddGsAD(sceVif1Packet *packet, int addr, u64 data);
extern void sceVif1PkCloseGifTag(sceVif1Packet *packet);
extern void sceVif1PkCloseDirectCode(sceVif1Packet *packet);

void BeginMaterial__Q212Shader_Debug15AglShader_DebugP11AglMaterial(struct AglShader_Debug *self, struct AglMaterial *material)
{
    GifTag tag;

    aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(RENDER_PACKET, 0);
    tag.lo = GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    tag.hi = GIF_REG_AD;
    sceVif1PkCnt(RENDER_PACKET, 0);
    sceVif1PkAddCode(RENDER_PACKET, VIF_FLUSHA);
    sceVif1PkAddCode(RENDER_PACKET, VIF_NOP);
    sceVif1PkAlign(RENDER_PACKET, 2, 3);
    sceVif1PkOpenDirectCode(RENDER_PACKET, 0);
    sceVif1PkOpenGifTag(RENDER_PACKET, *(u128 *)&tag);
    sceVif1PkAddGsAD(RENDER_PACKET, GS_PRMODECONT, 0);
    sceVif1PkAddGsAD(RENDER_PACKET, GS_PRMODE, 0x4C);
    sceVif1PkAddGsAD(RENDER_PACKET, GS_ALPHA_1, GS_SET_ALPHA(0, 1, 2, 1, 0x80));
    sceVif1PkAddGsAD(RENDER_PACKET, GS_TEST_1, GS_SET_TEST(1, 2));
    sceVif1PkCloseGifTag(RENDER_PACKET);
    sceVif1PkCloseDirectCode(RENDER_PACKET);
    sceVif1PkAddCode(RENDER_PACKET, VIF_FLUSHA);
}
