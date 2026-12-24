/* BuildPacketPrim__18AglPs2BuildMeshInf -- 668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds one VU1 packet of a plain mesh: texture coordinates with the strip restart
 * flag, then colors and positions.
 */

typedef unsigned int u32;
typedef unsigned short u16;

struct AgxVertexElement;
struct sceVif1Packet;

typedef struct MeshInfo {
    int f00;                                /* 0x00 */
    struct sceVif1Packet *packet;           /* 0x04 */
    int pad_08;
    u16 *indices;                           /* 0x0C */
    char pad_10[8];
    const struct AgxVertexElement *posElement;    /* 0x18 */
    const struct AgxVertexElement *colorElement;  /* 0x1C */
    const struct AgxVertexElement *uvElement;     /* 0x20 */
    const struct AgxVertexElement *normalElement; /* 0x24 */
    char pad_28[0xC];
    u32 numVerts;                           /* 0x34 */
    u32 numSent;                            /* 0x38 */
    unsigned char compressPos;              /* 0x3C */
    u32 vuAddress;                          /* 0x40 */
    u32 firstVert;                          /* 0x44 */
    u32 packetVerts;                        /* 0x48 */
    int pad_4C;
    int primType;                           /* 0x50 */
    int pad_54;
    int *header;                            /* 0x58 */
} MeshInfo;

/* A 3.12 fixed point number. */
typedef struct Fixed12 {
    short value;
} Fixed12;

/* VIF codes. */
#define VIF_STCYCL(wl, cl) (0x01000000 | ((wl) << 8) | (cl))
#define VIF_UNPACK_V4_16(address, count) ((address) | ((count) << 16) | 0x6D000000)
#define VIF_UNPACK_V4_8U(address, count) ((address) | UnsignedCount(count) | 0x6E000000)
#define VIF_UNPACK_V3_32(address, count) ((address) | ((count) << 16) | 0x68000000)

extern u32 aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(int microCode);
extern void CalcVertsInPacket__18AglPs2BuildMeshInfRUiUiUiUi(MeshInfo *mesh, u32 *overlap,
    u32 vertSize, u32 reserved, u32 packetSize);
extern void BuildAddPacketHeader__18AglPs2BuildMeshInfb(MeshInfo *mesh, int first);
extern void sceVif1PkAddCode(struct sceVif1Packet *packet, u32 code);
extern void *sceVif1PkReserve(struct sceVif1Packet *packet, u32 words);
extern void ReadFixed2__H1Zt14ApeTFixedPoint4Zsi3i12b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01T3_v(
    MeshInfo *mesh, const struct AgxVertexElement *element, u32 vert, Fixed12 *u, Fixed12 *v);
extern int ReadADC__18AglPs2BuildMeshInfUiUiRUi(MeshInfo *mesh, u32 index, u32 vert, u32 *adc);
extern void ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUi(MeshInfo *mesh,
    const struct AgxVertexElement *element, u32 vert, u32 *color);
extern void ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(MeshInfo *mesh,
    const struct AgxVertexElement *element, u32 vert, float *x, float *y, float *z);
extern void BuildEndPacket__18AglPs2BuildMeshInf(MeshInfo *mesh);

/* The count field of an unpack code, with the flag for unsigned data. */
static __inline__ u32 UnsignedCount(u32 count)
{
    return (count << 16) | 0x4000;
}

/* Reserves room for a number of bytes. */
static __inline__ void *ReserveBytes(struct sceVif1Packet *packet, u32 size)
{
    return sceVif1PkReserve(packet, size / sizeof(u32));
}

void BuildPacketPrim__18AglPs2BuildMeshInf(MeshInfo *mesh)
{
    u32 overlap = 0;
    Fixed12 u;
    Fixed12 v;
    u32 adc;
    u32 i;
    short *out;
    u32 *colors;
    float *positions;

    CalcVertsInPacket__18AglPs2BuildMeshInfRUiUiUiUi(mesh, &overlap, 3, 2,
        aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(1));
    mesh->vuAddress = 0x8000;
    BuildAddPacketHeader__18AglPs2BuildMeshInfb(mesh, 1);

    sceVif1PkAddCode(mesh->packet, VIF_STCYCL(1, 3));
    sceVif1PkAddCode(mesh->packet, VIF_UNPACK_V4_16(mesh->vuAddress, mesh->packetVerts));
    out = ReserveBytes(mesh->packet, mesh->packetVerts * (4 * sizeof(short)));
    adc = 0;
    for (i = 0; i < mesh->packetVerts; i++) {
        ReadFixed2__H1Zt14ApeTFixedPoint4Zsi3i12b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01T3_v(
            mesh, mesh->uvElement, mesh->firstVert + i, &u, &v);
        ReadADC__18AglPs2BuildMeshInfUiUiRUi(mesh, i, mesh->firstVert + i, &adc);
        *out++ = u.value;
        *out++ = v.value;
        *out++ = 0xFFF;
        *out++ = adc;
    }

    sceVif1PkAddCode(mesh->packet, VIF_UNPACK_V4_8U(mesh->vuAddress + 1, mesh->packetVerts));
    colors = ReserveBytes(mesh->packet, mesh->packetVerts * sizeof(u32));
    for (i = 0; i < mesh->packetVerts; i++) {
        u32 color;

        ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUi(
            mesh, mesh->colorElement, mesh->firstVert + i, &color);
        *colors++ = color;
    }

    sceVif1PkAddCode(mesh->packet, VIF_UNPACK_V3_32(mesh->vuAddress + 2, mesh->packetVerts));
    positions = ReserveBytes(mesh->packet, mesh->packetVerts * (3 * sizeof(float)));
    for (i = 0; i < mesh->packetVerts; i++) {
        float x;
        float y;
        float z;

        ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(
            mesh, mesh->posElement, mesh->firstVert + i, &x, &y, &z);
        *positions++ = x;
        *positions++ = y;
        *positions++ = z;
    }

    BuildEndPacket__18AglPs2BuildMeshInf(mesh);

    mesh->numSent += mesh->packetVerts;
    mesh->firstVert += mesh->packetVerts;
    if (mesh->firstVert != mesh->numVerts) {
        /* The next packet repeats the last two vertices of the strip. */
        mesh->firstVert -= 2;
        mesh->firstVert += overlap;
    }
}
