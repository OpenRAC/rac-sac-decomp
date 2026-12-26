/* agxDrawPrimitive__F11AgxPrimTypeUiUi -- 1364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a run of vertices of the current vertex buffer as primitives of one type. When a
 * material is waiting it first loads the vector unit program and the texture, and sets the
 * render state. The vertices go to the vector unit in packets as large as it accepts; lines,
 * triangles and triangle strips are split over several packets, a strip with an overlap of
 * two vertices, and any other primitive type is cut off with a warning. For the other
 * types the retail code clears the flag that allows a split again in the loop, although it
 * is already clear.
 *
 * One test is a reconstruction: after the vertex buffer is locked, the pointer to it is
 * cleared when no vertices are left or the word with the lock is zero. The loop never gets
 * there without vertices, the lock is never zero, and the pointer is loaded again before
 * its next use, so the compiler drops the store and then the test. The trace of the test is
 * the end of a block behind the store of the lock: the size of a vertex is loaded only
 * there, the product with the first vertex has a register of its own, and the lock is worked
 * out in the second result register, not in the first. Every plain form mixes or reorders
 * these instructions.
 */

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AgxTexture {
    char pad_00[0x78];
} AgxTexture;

typedef struct AglTexture {
    char pad_00[0x38];
    AgxTexture agxTexture;          /* 0x38 */
} AglTexture;

typedef struct AglMaterial {
    char pad_00[0x14];
    AglTexture *texture[4];         /* 0x14 */
    char pad_24[0x04];
    unsigned char numTexture;       /* 0x28 */
    char pad_29[0x2F];
    int renderState[3];             /* 0x58 */
    unsigned short flag64;          /* 0x64 */
} AglMaterial;

typedef struct AgxVertex {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    unsigned int color;             /* 0x0C */
    float s;                        /* 0x10 */
    float t;                        /* 0x14 */
} AgxVertex;

typedef struct AgxBuffer {
    AgxVertex *vertices;            /* 0x00 */
    unsigned int sizeAndLock;       /* 0x04: size, lock state in bits 28-30 */
} AgxBuffer;

typedef struct AgxState {
    char pad_00[0x30];
    float matrix[4][4];             /* 0x30 */
    AglMaterial *material;          /* 0x70 */
    AglTexture *texture;            /* 0x74 */
    unsigned short colorMask;       /* 0x78 */
    AgxBuffer *vertexBuffer;        /* 0x7C */
} AgxState;

extern AgxState g_agx;
extern unsigned int D_FE_00226900;
/* "Prim verts truncated\n" */
extern const char D_FE_0012B6A0[];

extern void aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(sceVif1Packet *packet, int code);

extern unsigned int aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(int code);
extern void aglPs2VramDownloadTexturePATH2__FP13sceVif1PacketR10AgxTextureRUiT2(sceVif1Packet *packet, AgxTexture *texture, unsigned int *start, unsigned int *end);
extern void aglPs2RenderSetState__FP13sceVif1PacketR14AglRenderStateP10AglTextureT2(sceVif1Packet *packet, void *state, AglTexture *texture, AglTexture *second);
extern void aglPs2RenderSetMaterialStateNoTxr__FP13sceVif1PacketP11AglMaterial(sceVif1Packet *packet, AglMaterial *material);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern void sceVif1PkCnt(sceVif1Packet *packet, unsigned int flag);
extern void sceVif1PkOpenUpkCode(sceVif1Packet *packet, unsigned short address, unsigned int command, unsigned int cl, unsigned int wl);
extern void sceVif1PkCloseUpkCode(sceVif1Packet *packet);
extern void sceVif1PkAddUpkData128N(sceVif1Packet *packet, const void *data, unsigned int count);
extern void sceVif1PkAddUpkData32(sceVif1Packet *packet, unsigned int data);
extern void sceVif1PkAddUpkData64(sceVif1Packet *packet, unsigned long data);
extern void sceVif1PkAddData(sceVif1Packet *packet, unsigned int data);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void *sceVif1PkReserve(sceVif1Packet *packet, unsigned int words);

static __inline__ void FlushMaterial(void)
{
    if (g_agx.material != 0) {
        aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(((sceVif1Packet *)0x70000010), 1);
        if (g_agx.material->numTexture != 0) {
            unsigned int start = D_FE_00226900;
            unsigned int end = 0xFFD00;
            AglTexture *texture = g_agx.texture;

            if (texture == 0) {
                texture = g_agx.material->texture[0];
            }
            aglPs2VramDownloadTexturePATH2__FP13sceVif1PacketR10AgxTextureRUiT2(((sceVif1Packet *)0x70000010), &texture->agxTexture, &start, &end);
            aglPs2RenderSetState__FP13sceVif1PacketR14AglRenderStateP10AglTextureT2(((sceVif1Packet *)0x70000010), g_agx.material->renderState, texture, 0);
        } else {
            aglPs2RenderSetMaterialStateNoTxr__FP13sceVif1PacketP11AglMaterial(((sceVif1Packet *)0x70000010), g_agx.material);
        }
        g_agx.colorMask = g_agx.material->flag64 != 0 ? 0 : 0xFFFF;
        g_agx.material = 0;
        g_agx.texture = 0;
    }
}

static __inline__ const AgxVertex *Lock(AgxBuffer *self, unsigned int state)
{
    unsigned int sizeAndLock = self->sizeAndLock & 0x8FFFFFFF;

    sizeAndLock |= state;
    self->sizeAndLock = sizeAndLock;
    return self->vertices;
}

static __inline__ void *Reserve(unsigned int size)
{
    return sceVif1PkReserve(((sceVif1Packet *)0x70000010), size / 4);
}

static __inline__ unsigned long MakeTag(unsigned long count, unsigned long last, unsigned long start, unsigned long registers)
{
    return count | last << 15 | start | registers << 60;
}

static __inline__ void SendTexCoords(const AgxVertex *vertices, unsigned int count)
{
    short *out;
    const AgxVertex *vertex;
    unsigned int i;

    sceVif1PkAddCode(((sceVif1Packet *)0x70000010), (count << 16) | 0x65008002);
    out = Reserve(count * 4);
    vertex = vertices;
    for (i = 0; i < count; i++) {
        int s = (int)(vertex->s * 4095.0f);
        int t = (int)(vertex->t * 4095.0f);

        *out++ = s;
        *out++ = t;
        vertex++;
    }
}

static __inline__ void SendColors(const AgxVertex *vertices, unsigned int count)
{
    unsigned int *out;
    const AgxVertex *vertex;
    unsigned int i;

    sceVif1PkAddCode(((sceVif1Packet *)0x70000010), (count << 16) | 0x6E00C003);
    out = Reserve(count * 4);
    vertex = vertices;
    for (i = 0; i < count; i++) {
        *out++ = (vertex->color & 0xFEFEFEFE) >> 1;
        vertex++;
    }
}

static __inline__ void SendPositions(const AgxVertex *vertices, unsigned int count)
{
    float *out;
    const AgxVertex *vertex;
    unsigned int i;

    sceVif1PkAddCode(((sceVif1Packet *)0x70000010), (count << 16) | 0x68008004);
    out = Reserve(count * 12);
    vertex = vertices;
    for (i = 0; i < count; i++) {
        *out++ = vertex->x;
        *out++ = vertex->y;
        *out++ = vertex->z;
        vertex++;
    }
}

void agxDrawPrimitive__F11AgxPrimTypeUiUi(int type, unsigned int count, unsigned int first)
{
    int split;
    unsigned int overlap;
    unsigned int most;
    unsigned long start;

    if (count == 0) {
        return;
    }
    FlushMaterial();
    sceVif1PkCnt(((sceVif1Packet *)0x70000010), 0);
    split = 1;
    overlap = 0;
    sceVif1PkOpenUpkCode(((sceVif1Packet *)0x70000010), 0x8000, 0x6C, 4, 4);
    sceVif1PkAddUpkData128N(((sceVif1Packet *)0x70000010), g_agx.matrix, 4);
    sceVif1PkCloseUpkCode(((sceVif1Packet *)0x70000010));
    sceVif1PkAddData(((sceVif1Packet *)0x70000010), 0x14000004);
    sceVif1PkAddData(((sceVif1Packet *)0x70000010), 0x17000000);
    most = (aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(1) - 2) / 3;
    switch (type) {
    case 1:
    case 3:
        break;
    case 4:
        overlap = 2;
        break;
    default:
        split = 0;
        break;
    }
    start = (unsigned long)(type | 0x58) << 47 | 1UL << 46;
    do {
        unsigned int number = count;
        const AgxVertex *vertices;
        AgxBuffer *buffer;

        if (most < count) {
            number = most;
            if (!split) {
                Warn__6ApeLogPCce(D_FE_0012B6A0);
            }
        }
        switch (type) {
        case 3:
            number = number / 3 * 3;
            break;
        case 1:
            number = number / 2 * 2;
            break;
        case 4:
            break;
        default:
            split = 0;
            break;
        }
        sceVif1PkCnt(((sceVif1Packet *)0x70000010), 0);
        sceVif1PkOpenUpkCode(((sceVif1Packet *)0x70000010), 0x8000, 0x6C, 4, 4);
        sceVif1PkAddUpkData32(((sceVif1Packet *)0x70000010), type);
        sceVif1PkAddUpkData32(((sceVif1Packet *)0x70000010), g_agx.colorMask);
        sceVif1PkReserve(((sceVif1Packet *)0x70000010), 2);
        sceVif1PkAddUpkData64(((sceVif1Packet *)0x70000010), MakeTag(number, 1, start, 3));
        sceVif1PkAddUpkData64(((sceVif1Packet *)0x70000010), 0x512);
        sceVif1PkCloseUpkCode(((sceVif1Packet *)0x70000010));
        buffer = g_agx.vertexBuffer;
        vertices = Lock(buffer, 0x10000000);
        if (count == 0 || buffer->sizeAndLock == 0) {
            buffer = 0;
        }
        vertices += first;
        count -= number;
        first += number;
        sceVif1PkAddCode(((sceVif1Packet *)0x70000010), 0x01000103);
        SendTexCoords(vertices, number);
        SendColors(vertices, number);
        SendPositions(vertices, number);
        sceVif1PkAddCode(((sceVif1Packet *)0x70000010), 0x13000000);
        sceVif1PkAddCode(((sceVif1Packet *)0x70000010), 0x17000000);
        sceVif1PkAddCode(((sceVif1Packet *)0x70000010), 0x13000000);
        if (count != 0) {
            count += overlap;
            first -= overlap;
        }
    } while (count != 0 && split);
}
