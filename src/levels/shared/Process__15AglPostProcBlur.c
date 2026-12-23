/* Process__15AglPostProcBlur -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the blur effect: copies the frame down and up the chain of smaller
 * surfaces and blends the blurred result back onto it.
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

typedef struct AglPostProcBlur {
    char pad_00[0x18];
    float strength;          /* 0x18 */
} AglPostProcBlur;

extern AglPs2VramBuf _14AglPostProcMgr$s_fxSurf[5];

extern void InitSurfaces__14AglPostProcMgr(void);
extern void sceVif1PkCnt(sceVif1Packet *packet, unsigned int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state,
                                                        unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(AglPostProcBlur *self,
    sceVif1Packet *packet, AglPs2VramBuf *src, AglPs2VramBuf *dst, unsigned char filter);
extern void ApplyToFB__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2(AglPostProcBlur *self,
    sceVif1Packet *packet, AglPs2VramBuf *src, AglPs2VramBuf *dst);

/* The VIF1 packet that lives in the scratchpad. */
#define SCRATCH_PACKET ((sceVif1Packet *)0x70000010)

void Process__15AglPostProcBlur(AglPostProcBlur *self)
{
    if (self->strength < 0.01f) {
        return;
    }

    InitSurfaces__14AglPostProcMgr();
    sceVif1PkCnt(SCRATCH_PACKET, 0);
    sceVif1PkAddCode(SCRATCH_PACKET, 0x13000000);
    sceVif1PkAddCode(SCRATCH_PACKET, 0);

    aglPs2RenderBeginState__FP13sceVif1Packet(SCRATCH_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x47, 0x31001);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x42, 0x8000000068L);
    aglPs2RenderEndState__FP13sceVif1Packet(SCRATCH_PACKET);

    CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
        &_14AglPostProcMgr$s_fxSurf[0], &_14AglPostProcMgr$s_fxSurf[1], 0);
    CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
        &_14AglPostProcMgr$s_fxSurf[1], &_14AglPostProcMgr$s_fxSurf[2], 1);
    CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
        &_14AglPostProcMgr$s_fxSurf[2], &_14AglPostProcMgr$s_fxSurf[3], 1);
    CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
        &_14AglPostProcMgr$s_fxSurf[3], &_14AglPostProcMgr$s_fxSurf[4], 1);
    CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
        &_14AglPostProcMgr$s_fxSurf[4], &_14AglPostProcMgr$s_fxSurf[3], 1);
    CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
        &_14AglPostProcMgr$s_fxSurf[3], &_14AglPostProcMgr$s_fxSurf[2], 1);
    CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(self, SCRATCH_PACKET,
        &_14AglPostProcMgr$s_fxSurf[2], &_14AglPostProcMgr$s_fxSurf[1], 1);
    ApplyToFB__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2(self, SCRATCH_PACKET,
        &_14AglPostProcMgr$s_fxSurf[1], &_14AglPostProcMgr$s_fxSurf[0]);
    sceVif1PkAddCode(SCRATCH_PACKET, 0x13000000);
}
