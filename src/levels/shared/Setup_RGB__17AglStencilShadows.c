/* Setup_RGB__17AglStencilShadows -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shadow pass that counts in a separate 16-bit colour buffer:
 * lays the buffer out, clears it and sets the blending and the depth test.
 */

struct AglStencilShadows;
struct sceVif1Packet;

/* A frame, depth or texture buffer in video memory. */
typedef struct AglPs2VramBuf {
    unsigned int address;           /* 0x00, in words */
    unsigned int width;             /* 0x04 */
    unsigned int height;            /* 0x08 */
    int format;                     /* 0x0C */
    unsigned int bytesPerPixel;     /* 0x10 */
    unsigned int size;              /* 0x14, in words */
    int widthShift;                 /* 0x18 */
} AglPs2VramBuf;

typedef struct AglPs2BlitState {
    const int *color;               /* 0x00 */
    unsigned char flags;            /* 0x04 */
    int mode;                       /* 0x08 */
    int field_0C;                   /* 0x0C */
    int field_10;                   /* 0x10 */
    int field_14;                   /* 0x14 */
    int field_18;                   /* 0x18 */
} AglPs2BlitState;

/* The packet under construction lives in the scratchpad. */
#define RENDER_PACKET ((struct sceVif1Packet *)0x70000010)

typedef struct AglGlobals {
    int field_00;                   /* 0x00 */
    unsigned short width;           /* 0x04 */
    unsigned short height;          /* 0x06 */
} AglGlobals;

extern AglGlobals gaglGlobals;
extern int D_FE_0022686C;
extern unsigned int D_FE_002268E4;
extern AglPs2VramBuf D_FE_00226AE0;
extern const int D_FE_00109D10[4];

extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void aglPs2RenderBeginState__FP13sceVif1Packet(struct sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(struct sceVif1Packet *packet,
                                                        unsigned int state, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(struct sceVif1Packet *packet);
extern void aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(
    struct sceVif1Packet *packet, const AglPs2VramBuf *target, const AglPs2BlitState *state);

static __inline__ void InitBlitState(AglPs2BlitState *state, const int *color, unsigned char flags,
                                     int mode)
{
    state->color = color;
    state->flags = flags;
    state->mode = mode;
    state->field_0C = 0;
    state->field_10 = 0;
    state->field_14 = 0;
    state->field_18 = 0;
}

static __inline__ void InitVramBuf(AglPs2VramBuf *buf, unsigned int address, unsigned int width,
                                   unsigned int height, int widthShift, unsigned int bytesPerPixel,
                                   int format)
{
    buf->width = width;
    buf->height = height;
    buf->format = format;
    buf->bytesPerPixel = bytesPerPixel;
    buf->widthShift = widthShift;
    buf->size = ApeAlign__H1ZUi_X01Ui_X01(ApeAlign__H1ZUi_X01Ui_X01(width, 64)
                                              * ApeAlign__H1ZUi_X01Ui_X01(height, 64)
                                              * buf->bytesPerPixel,
                                          0x2000) / 4;
    buf->address = address / 4;
}

void Setup_RGB__17AglStencilShadows(struct AglStencilShadows *self)
{
    AglPs2BlitState state;

    InitVramBuf(&D_FE_00226AE0, D_FE_002268E4 * 4, gaglGlobals.width, gaglGlobals.height, 10, 2,
                0x10);
    aglPs2RenderBeginState__FP13sceVif1Packet(RENDER_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(RENDER_PACKET, 0x42, 0x8000000064UL);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(RENDER_PACKET, 0x47, 0x31001);
    aglPs2RenderEndState__FP13sceVif1Packet(RENDER_PACKET);
    InitBlitState(&state, D_FE_00109D10, 0, D_FE_0022686C);
    aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(
        RENDER_PACKET, &D_FE_00226AE0, &state);
    aglPs2RenderBeginState__FP13sceVif1Packet(RENDER_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(RENDER_PACKET, 0x42, 0x8000000068UL);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(RENDER_PACKET, 0x46, 0);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(RENDER_PACKET, 0x47, 0x51001);
    aglPs2RenderEndState__FP13sceVif1Packet(RENDER_PACKET);
}
