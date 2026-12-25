/* RenderShadowVolume__17AglStencilShadowsP19AglShadowVolumeMeshRC22AglShadowRenderingElemP24AglShadowVolumeOutVertex -- 940 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Uploads the shadow volume microprogram and its constants, then sends the
 * volume's triangles to VU1 in batches that fit one packet.
 * As in the retail code, the packet size is divided by a vertex size of one, and
 * the result of the call that reserves two words of the batch header is dropped.
 * The function fills four fields of the element, although its symbol names it const.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

struct AglStencilShadows;

typedef struct AglShadowVolumeMesh {
    void *mesh;                     /* 0x0 */
    unsigned short numTriangles;    /* 0x4 */
} AglShadowVolumeMesh;

typedef struct AglShadowRenderingElem {
    float row0[3];                  /* 0x00 */
    int fogMask;                    /* 0x0C */
    float row1[3];                  /* 0x10 */
    float depthBias;                /* 0x1C */
    float row2[3];                  /* 0x20 */
    float depthSign;                /* 0x2C */
    float row3[3];                  /* 0x30 */
    int field_3C;                   /* 0x3C */
} AglShadowRenderingElem;

typedef struct AglShadowVolumeOutVertex {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} AglShadowVolumeOutVertex;

extern unsigned char s_1bitAlphaMethod;
extern unsigned char s_zfailMode;
extern float D_FE_00226864;
extern u128 D_FE_00109D20;
extern u128 D_FE_00109D30;

extern void aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(unsigned int fifo, int microCode);
extern unsigned int aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(int microCode);
extern void sceVif1PkCnt(unsigned int fifo, unsigned int count);
extern void sceVif1PkOpenUpkCode(unsigned int fifo, unsigned int a1, unsigned int a2,
                                 unsigned int a3, unsigned int a4);
extern void sceVif1PkAddUpkData32(unsigned int fifo, unsigned int data);
extern void sceVif1PkAddUpkData64(unsigned int fifo, unsigned long data);
extern void sceVif1PkAddUpkData128(unsigned int fifo, u128 data);
extern void sceVif1PkAddUpkData128N(unsigned int fifo, void *data, unsigned int count);
extern void sceVif1PkCloseUpkCode(unsigned int fifo);
extern void sceVif1PkAddData(unsigned int fifo, unsigned int data);
extern void sceVif1PkAddCode(unsigned int fifo, unsigned int code);
extern void *sceVif1PkReserve(unsigned int fifo, unsigned int words);

#define VIF_PACKET 0x70000010

static __inline__ unsigned long MakeGifTag(unsigned long nloop, unsigned long eop, unsigned long pre, unsigned long prim,
                                           unsigned long flg, unsigned long nreg)
{
    return nloop | (eop << 15) | ((pre | (prim << 1)) << 46) | (flg << 58) | (nreg << 60);
}

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

static __inline__ unsigned int GetMaxVertices(unsigned int packetSize, unsigned int vertexSize)
{
    return packetSize / vertexSize;
}

void RenderShadowVolume__17AglStencilShadowsP19AglShadowVolumeMeshRC22AglShadowRenderingElemP24AglShadowVolumeOutVertex(struct AglStencilShadows *self, AglShadowVolumeMesh *volume, AglShadowRenderingElem *elem, AglShadowVolumeOutVertex *vertices)
{
    unsigned int numVertices;
    unsigned int remaining;
    unsigned int maxVertices;
    unsigned int first;
    int fogMask;
    float depthBias;
    float depthSign;
    int field_3C;

    if (volume->numTriangles != 0) {
        aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(VIF_PACKET, 8);

        fogMask = s_1bitAlphaMethod ? 0 : 0x8000;
        depthBias = s_zfailMode ? D_FE_00226864 * 0.0625f : 0.0f;
        depthSign = s_zfailMode ? -1.0f : 1.0f;
        field_3C = s_zfailMode ? 0 : 2;
        elem->fogMask = fogMask;
        elem->depthBias = depthBias;
        elem->depthSign = depthSign;
        elem->field_3C = field_3C;

        sceVif1PkCnt(VIF_PACKET, 0);
        sceVif1PkOpenUpkCode(VIF_PACKET, 0x8000, 0x6C, 4, 4);
        sceVif1PkAddUpkData128N(VIF_PACKET, elem, 4);
        if (s_zfailMode && !s_1bitAlphaMethod) {
            sceVif1PkAddUpkData128(VIF_PACKET, D_FE_00109D20);
            sceVif1PkAddUpkData128(VIF_PACKET, D_FE_00109D30);
        } else {
            sceVif1PkAddUpkData128(VIF_PACKET, D_FE_00109D30);
            sceVif1PkAddUpkData128(VIF_PACKET, D_FE_00109D20);
        }
        sceVif1PkCloseUpkCode(VIF_PACKET);
        sceVif1PkAddData(VIF_PACKET, 0x14000004);
        sceVif1PkAddData(VIF_PACKET, 0x17000000);

        first = 0;
        numVertices = volume->numTriangles * 3;
        maxVertices = GetMaxVertices(aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(8) - 2, 1);
        remaining = numVertices;
        do {
            unsigned int count;
            unsigned int i;
            float *out;
            unsigned int size;
            AglShadowVolumeOutVertex *in;

            count = Min(remaining, maxVertices);
            count = count / 3 * 3;

            sceVif1PkCnt(VIF_PACKET, 0);
            sceVif1PkOpenUpkCode(VIF_PACKET, 0x8000, 0x6C, 4, 4);
            sceVif1PkAddUpkData32(VIF_PACKET, 3);
            sceVif1PkAddUpkData32(VIF_PACKET, 0);
            sceVif1PkReserve(VIF_PACKET, 2);
            sceVif1PkAddUpkData64(VIF_PACKET, MakeGifTag(count, 1, 1, 0x4D, 0, 2));
            sceVif1PkAddUpkData64(VIF_PACKET, 0x51);
            sceVif1PkCloseUpkCode(VIF_PACKET);
            sceVif1PkAddCode(VIF_PACKET, 0x01000404);
            sceVif1PkAddCode(VIF_PACKET, (count << 16) | 0x68008002);

            size = count * sizeof(AglShadowVolumeOutVertex);
            out = sceVif1PkReserve(VIF_PACKET, size / 4);
            in = &vertices[first];
            for (i = 0; i < count; i++, in++) {
                *out++ = in->x;
                *out++ = in->y;
                *out++ = in->z;
            }
            sceVif1PkAddCode(VIF_PACKET, 0x13000000);
            sceVif1PkAddCode(VIF_PACKET, 0x17000000);
            sceVif1PkAddCode(VIF_PACKET, 0x13000000);
            remaining -= count;
            first += count;
        } while (remaining != 0);
    }
}
