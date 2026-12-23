/* aglPs2RenderSetSrcState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds a video memory buffer as the source texture of a blit: flushes the
 * texture cache, then sets the texture, filter and clamp registers.
 */

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AglPs2VramBuf {
    unsigned int base;           /* 0x00 in words */
    unsigned int width;          /* 0x04 */
    unsigned int height;         /* 0x08 */
    unsigned int bitsPerPixel;   /* 0x0C */
    unsigned int bytesPerPixel;  /* 0x10 */
    unsigned int size;           /* 0x14 in words */
    unsigned int format;         /* 0x18 */
} AglPs2VramBuf;

typedef struct AglPs2BlitState {
    int field_00;                    /* 0x00 */
    unsigned char flags;             /* 0x04 */
} AglPs2BlitState;

/* AglPs2BlitState flags */
#define BLIT_KEEP_TEXTURE 0x04
#define BLIT_KEEP_FILTER 0x08
#define BLIT_POINT_SAMPLE 0x10
#define BLIT_USE_ALPHA 0x20

#define GS_TEX1(mmag, mmin) \
    (((unsigned long long)(mmag) << 5) | ((unsigned long long)(mmin) << 6))

#define GS_CLAMP(wms, wmt, maxu, maxv)                                     \
    ((unsigned long long)(wms) | ((unsigned long long)(wmt) << 2) |        \
     ((unsigned long long)(maxu) << 14) | ((unsigned long long)(maxv) << 34))

extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state,
                                                        unsigned long long value);

static __inline__ unsigned int AtLeastOne(unsigned int value)
{
    unsigned int result = 1;

    if (value != 0) {
        result = value;
    }
    return result;
}

/* Base two logarithm, rounded up. */
static __inline__ unsigned int Log2(unsigned int value)
{
    int bit = 31;
    unsigned int mask = 0x80000000;

    while (!(value & mask) && bit > 0) {
        mask >>= 1;
        bit--;
    }
    return (value > (unsigned int)(1 << bit)) ? bit + 1 : bit;
}

static __inline__ unsigned long long MakeTex0(unsigned int tbp, unsigned int tbw, unsigned int psm, unsigned int width,
                                              unsigned int height, unsigned long long tcc)
{
    unsigned int tw = Log2(width);
    unsigned int th = Log2(height);
    unsigned long long tex0 = tbp;

    tex0 |= (unsigned long long)tbw << 14;
    tex0 |= (unsigned long long)psm << 20;
    tex0 |= (unsigned long long)tw << 26;
    tex0 |= (unsigned long long)th << 30;
    tex0 |= tcc << 34;
    return tex0;
}

void aglPs2RenderSetSrcState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(
    sceVif1Packet *packet, const AglPs2VramBuf *src, const AglPs2BlitState *state)
{
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(packet, 0x3F, 1);

    if (!(state->flags & BLIT_KEEP_TEXTURE)) {
        aglPs2RenderSetState__FP13sceVif1PacketUiUl(
            packet, 6, MakeTex0(src->base >> 6, AtLeastOne(src->width >> 6), src->format, src->width, src->height,
                                (state->flags & BLIT_USE_ALPHA) != 0));
    }

    if (!(state->flags & BLIT_KEEP_FILTER)) {
        unsigned long long linear = (state->flags & BLIT_POINT_SAMPLE) == 0;

        aglPs2RenderSetState__FP13sceVif1PacketUiUl(packet, 0x14, GS_TEX1(linear, linear));
    }

    aglPs2RenderSetState__FP13sceVif1PacketUiUl(packet, 8, GS_CLAMP(2, 2, src->width - 1, src->height - 1));
}
