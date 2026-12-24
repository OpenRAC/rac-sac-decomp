/* Ps2BinkBufferBlit__8AglMovieP13PS2BINKBUFFER -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Uploads a decoded Bink frame to video memory and draws it, scaled and
 * placed as the movie asks, onto the current draw buffer. For buffer format 3 the
 * pixel format is set to 0 although it already is 0; the retail code makes the
 * same redundant assignment.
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

typedef struct AglPs2BlitState {
    const void *color;       /* 0x00 */
    unsigned char flags;     /* 0x04 */
    char pad_05[3];
    unsigned int mode;       /* 0x08 */
    int x;                   /* 0x0C */
    int y;                   /* 0x10 */
    int width;               /* 0x14 */
    int height;              /* 0x18 */
} AglPs2BlitState;

typedef struct PS2BINKBUFFER {
    void *storage;           /* 0x00 */
    unsigned int pitch;      /* 0x04 */
    int width;               /* 0x08 */
    int height;              /* 0x0C */
    unsigned int format;     /* 0x10 */
    int offsetX;             /* 0x14 */
    int offsetY;             /* 0x18 */
} PS2BINKBUFFER;

typedef struct AglMovie {
    char pad_000[0x108];
    float scaleX;            /* 0x108 */
    float scaleY;            /* 0x10C */
} AglMovie;

typedef struct PlatformGlobals {
    char pad_000[0x34C];
    unsigned int blitMode;      /* 0x34C */
    char pad_350[0x20];
    AglPs2VramBuf frontBuffer;  /* 0x370 */
    AglPs2VramBuf backBuffer;   /* 0x38C */
    char pad_3A8[0x80];
    unsigned char drawIndex;    /* 0x428 */
    char pad_429[0x2F];
    unsigned long field_458;    /* 0x458 */
    unsigned long field_460;    /* 0x460 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern unsigned int D_FE_002268E4;

extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void sceVif1PkRefLoadImage(sceVif1Packet *packet, unsigned short bp, unsigned int psm,
                                  unsigned short bw, void *image, unsigned int size,
                                  unsigned int x, unsigned int y, unsigned int width,
                                  unsigned int height);
extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state,
                                                        unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
    sceVif1Packet *packet, const AglPs2VramBuf *src, const AglPs2VramBuf *dst,
    const AglPs2BlitState *state);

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

static __inline__ void ConstructVramBuf(AglPs2VramBuf *self)
{
    self->address = 0;
    self->width = 0;
    self->height = 0;
    self->bitsPerPixel = 0;
    self->bytesPerPixel = 0;
    self->size = 0;
    self->format = 0;
}

static __inline__ void SetFormat(AglPs2VramBuf *self, unsigned int format)
{
    switch (format) {
    case 0:
    case 48:
        self->bitsPerPixel = 32;
        self->bytesPerPixel = 4;
        break;
    case 1:
    case 49:
        self->bitsPerPixel = 24;
        self->bytesPerPixel = 4;
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        self->bitsPerPixel = 16;
        self->bytesPerPixel = 2;
        break;
    }
    self->format = format;
}

static __inline__ void SetupVramBuf(AglPs2VramBuf *self, unsigned int address, unsigned int width,
                                    unsigned int height, unsigned int format)
{
    SetFormat(self, format);
    self->width = width;
    self->height = height;
    self->size = ApeAlign__H1ZUi_X01Ui_X01(ApeAlign__H1ZUi_X01Ui_X01(width, 64) *
                                           ApeAlign__H1ZUi_X01Ui_X01(height, 64) *
                                           self->bytesPerPixel, 0x2000) >> 2;
    self->address = address >> 2;
}

/* Starts a blit without colour or flags at the given position. */
static __inline__ void InitBlitState(AglPs2BlitState *self, int x, int y,
                                     unsigned int mode)
{
    self->color = 0;
    self->flags = 0;
    self->mode = mode;
    self->x = x;
    self->y = y;
}

void Ps2BinkBufferBlit__8AglMovieP13PS2BINKBUFFER(AglMovie *self, PS2BINKBUFFER *buffer)
{
    AglPs2VramBuf image;
    AglPs2VramBuf target;
    AglPs2BlitState state;
    unsigned int address;
    unsigned int psm;

    address = D_FE_002268E4;
    psm = buffer->format == 8 ? 10 : 0;
    if (buffer->format == 1) {
        psm = 1;
    }
    if (buffer->format == 3) {
        psm = 0;
    }
    sceVif1PkRefLoadImage(SCRATCH_PACKET, address >> 6, psm, BufferWidth(buffer->width),
                          buffer->storage, (buffer->pitch * buffer->height) >> 4, 0, 0,
                          buffer->width, buffer->height);

    ConstructVramBuf(&image);
    SetupVramBuf(&image, address * 4, buffer->width, buffer->height, psm);
    target = *GetDrawBuffer(&gplatformGlobals);

    aglPs2RenderBeginState__FP13sceVif1Packet(SCRATCH_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x3F, 1);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x42, 0x8000000064L);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x47, 0x31001);
    aglPs2RenderEndState__FP13sceVif1Packet(SCRATCH_PACKET);

    InitBlitState(&state, buffer->offsetX, buffer->offsetY, gplatformGlobals.blitMode);
    state.width = (int)(buffer->width * self->scaleX);
    state.height = (int)(buffer->height * self->scaleY);
    aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
        SCRATCH_PACKET, &image, &target, &state);

    aglPs2RenderBeginState__FP13sceVif1Packet(SCRATCH_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x4C, gplatformGlobals.field_458);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SCRATCH_PACKET, 0x4E, gplatformGlobals.field_460);
    aglPs2RenderEndState__FP13sceVif1Packet(SCRATCH_PACKET);
}
