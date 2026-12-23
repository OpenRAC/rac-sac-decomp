/* Process__16AglPostProcBloom -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the bloom effect: captures the bright parts of the frame, blurs them
 * by copying down and up the chain of surfaces, and adds the result back.
 */

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AglPs2VramBuf {
    unsigned int address;        /* 0x00, in words */
    unsigned int width;          /* 0x04 */
    unsigned int height;         /* 0x08 */
    unsigned int bitsPerPixel;   /* 0x0C */
    unsigned int bytesPerPixel;  /* 0x10 */
    unsigned int size;           /* 0x14, in words */
    unsigned int format;         /* 0x18 */
} AglPs2VramBuf;

typedef struct AglPostProcBloom {
    char pad_00[0x20];
    float red;               /* 0x20 */
    float green;             /* 0x24 */
    float blue;              /* 0x28 */
    float field_2C;          /* 0x2C */
    float scale;             /* 0x30 */
} AglPostProcBloom;

typedef struct PlatformGlobals {
    char pad_000[0x370];
    AglPs2VramBuf frontBuffer;  /* 0x370 */
    AglPs2VramBuf backBuffer;   /* 0x38C */
    char pad_3A8[0x80];
    unsigned char drawIndex;    /* 0x428 */
    char pad_429[0x47];
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern unsigned int D_FE_00109CE0;
extern AglPs2VramBuf _14AglPostProcMgr$s_fxSurf[5];

extern void InitSurfaces__14AglPostProcMgr(void);
extern void sceVif1PkCnt(sceVif1Packet *packet, unsigned int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state,
                                                        unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void CaptureFB__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2(AglPostProcBloom *self,
    sceVif1Packet *packet, AglPs2VramBuf *src, AglPs2VramBuf *dst);
extern void CopySurface__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2Uc(AglPostProcBloom *self,
    sceVif1Packet *packet, AglPs2VramBuf *src, AglPs2VramBuf *dst, unsigned char filter);
extern void ApplyToFB__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2(AglPostProcBloom *self,
    sceVif1Packet *packet, AglPs2VramBuf *src, AglPs2VramBuf *dst);

/* The VIF1 packet that lives in the scratchpad. */
#define SCRATCH_PACKET ((sceVif1Packet *)0x70000010)

/* Buffer width in units of 64 pixels, at least one. */
static __inline__ unsigned int BufferWidth(unsigned int width)
{
    return (width >> 6) ? (width >> 6) : 1;
}

/* The buffer that is being drawn to in this frame. */
static __inline__ AglPs2VramBuf *GetDrawBuffer(PlatformGlobals *self)
{
    return self->drawIndex == 0 ? &self->frontBuffer : &self->backBuffer;
}

void Process__16AglPostProcBloom(AglPostProcBloom *self)
{
    AglPs2VramBuf *surfaces;
    AglPs2VramBuf *target;
    unsigned int i;

    if (self->scale < 0.01f) {
        return;
    }

    InitSurfaces__14AglPostProcMgr();
    sceVif1PkCnt(SCRATCH_PACKET, 0);
    sceVif1PkAddCode(SCRATCH_PACKET, 0x13000000);
    sceVif1PkAddCode(SCRATCH_PACKET, 0);

    aglPs2RenderBeginState__FP13sceVif1Packet(SCRATCH_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x47, 0x31001);
    aglPs2RenderEndState__FP13sceVif1Packet(SCRATCH_PACKET);

    surfaces = _14AglPostProcMgr$s_fxSurf;
    CaptureFB__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2(self, SCRATCH_PACKET,
        &surfaces[0], &surfaces[1]);

    aglPs2RenderBeginState__FP13sceVif1Packet(SCRATCH_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x42, 0x8000000068L);
    aglPs2RenderEndState__FP13sceVif1Packet(SCRATCH_PACKET);

    for (i = 0; i < D_FE_00109CE0; i++) {
        CopySurface__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
            &surfaces[1], &surfaces[2], 1);
        CopySurface__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
            &surfaces[2], &surfaces[3], 1);
        CopySurface__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
            &surfaces[3], &surfaces[4], 1);
        CopySurface__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
            &surfaces[4], &surfaces[3], 1);
        CopySurface__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
            &surfaces[3], &surfaces[2], 1);
        CopySurface__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
            &surfaces[2], &surfaces[1], 1);
    }

    ApplyToFB__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2(self, SCRATCH_PACKET,
        &surfaces[1], &surfaces[0]);

    aglPs2RenderBeginState__FP13sceVif1Packet(SCRATCH_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x1A, 0);
    target = GetDrawBuffer(&gplatformGlobals);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x4C,
        (unsigned long)(target->address >> 11) |
        ((unsigned long)BufferWidth(target->width) << 16));
    aglPs2RenderEndState__FP13sceVif1Packet(SCRATCH_PACKET);
    sceVif1PkAddCode(SCRATCH_PACKET, 0x13000000);
}
