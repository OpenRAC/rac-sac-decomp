/* aglPs2RenderFullScreenQuadJitterSprite__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the source buffer over the destination four times as a full-screen
 * sprite, each pass with its own sub-pixel texture offset, blending the passes.
 */

typedef unsigned int u_long128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AglPs2VramBuf {
    unsigned int base;    /* 0x00 */
    unsigned int width;   /* 0x04 */
    unsigned int height;  /* 0x08 */
} AglPs2VramBuf;

typedef struct AglPs2BlitState {
    const u_long128 *color;  /* 0x00 */
    unsigned char flags;     /* 0x04 */
    char pad_05[3];
    unsigned int depth;      /* 0x08 */
} AglPs2BlitState;

typedef struct PlatformGlobals {
    char pad_000[0x368];
    int offsetX;  /* 0x368 */
    int offsetY;  /* 0x36C */
} PlatformGlobals;

typedef union GifData {
    u_long128 qword;
    unsigned long long part[2];
    struct {
        int x;
        int y;
        unsigned long long z;
    } pos;
} GifData;

#define GIF_TAG(nloop, eop, pre, prim, flg, nreg)                              \
    ((unsigned long long)(nloop) | ((unsigned long long)(eop) << 15) |         \
     ((unsigned long long)(pre) << 46) | ((unsigned long long)(prim) << 47) |  \
     ((unsigned long long)(flg) << 58) | ((unsigned long long)(nreg) << 60))

#define GS_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix)                                  \
    ((unsigned long long)(prim) | ((unsigned long long)(iip) << 3) |                            \
     ((unsigned long long)(tme) << 4) | ((unsigned long long)(fge) << 5) |                      \
     ((unsigned long long)(abe) << 6) | ((unsigned long long)(aa1) << 7) |                      \
     ((unsigned long long)(fst) << 8) | ((unsigned long long)(ctxt) << 9) |                     \
     ((unsigned long long)(fix) << 10))

extern PlatformGlobals gplatformGlobals;
extern const u_long128 D_FE_00108F80;
extern signed char D_FE_00108F90[4][2];
extern unsigned char D_FE_00108F98[4];

extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);
extern void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flags);
extern void sceVif1PkCloseDirectCode(sceVif1Packet *packet);
extern void sceVif1PkOpenGifTag(sceVif1Packet *packet, u_long128 tag);
extern void sceVif1PkCloseGifTag(sceVif1Packet *packet);
extern void sceVif1PkAddUpkData128(sceVif1Packet *packet, u_long128 data);

/* Whole pixels to 12.4 fixed point; texels are sampled at their centre. */
static __inline__ int ToFixed(int x)
{
    return x << 4;
}

static __inline__ int ToTexel(int x)
{
    return (x << 4) + 8;
}

void aglPs2RenderFullScreenQuadJitterSprite__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
    sceVif1Packet *packet, const AglPs2VramBuf *src, const AglPs2VramBuf *dst, const AglPs2BlitState *state)
{
    GifData tag;
    GifData xyz;
    GifData uv;
    const u_long128 *color;
    unsigned int i;
    int prim;
    int left, top, right, bottom;
    int width, height;

    color = state->color;
    if (color == 0) {
        color = &D_FE_00108F80;
    }

    sceVif1PkAlign(packet, 2, 3);
    sceVif1PkOpenDirectCode(packet, 0);

    left = 0;
    top = 0;
    right = src->width;
    bottom = src->height;
    width = dst->width;
    height = dst->height;

    for (i = 0; i < 4; i++) {
        prim = GS_PRIM(6, 0, 1, 0, D_FE_00108F98[i], 0, 1, 0, 0);
        tag.part[0] = GIF_TAG(0, 1, 1, prim, 0, 5);
        tag.part[1] = 0x53531;
        sceVif1PkOpenGifTag(packet, tag.qword);

        sceVif1PkAddUpkData128(packet, *color);

        uv.pos.x = ToTexel(left) + D_FE_00108F90[i][0];
        uv.pos.y = ToTexel(top) + D_FE_00108F90[i][1];
        uv.pos.z = 0;
        sceVif1PkAddUpkData128(packet, uv.qword);

        xyz.pos.x = gplatformGlobals.offsetX + ToFixed(left);
        xyz.pos.y = gplatformGlobals.offsetY + ToFixed(top);
        xyz.pos.z = state->depth;
        sceVif1PkAddUpkData128(packet, xyz.qword);

        uv.pos.x = ToTexel(right) + D_FE_00108F90[i][0];
        uv.pos.y = ToTexel(bottom) + D_FE_00108F90[i][1];
        sceVif1PkAddUpkData128(packet, uv.qword);

        xyz.pos.x += ToFixed(width);
        xyz.pos.y += ToFixed(height);
        sceVif1PkAddUpkData128(packet, xyz.qword);

        sceVif1PkCloseGifTag(packet);
    }

    sceVif1PkCloseDirectCode(packet);
}
