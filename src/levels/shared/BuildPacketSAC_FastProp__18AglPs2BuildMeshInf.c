/* BuildPacketSAC_FastProp__18AglPs2BuildMeshInf -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds one VU1 packet of a mesh: texture coordinates with the strip restart bit
 * beside them, then positions.
 *
 * Adapted from rac-sac-decomp src/levels/shared/BuildPacketDiffuse__18AglPs2BuildMeshInf.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;

/* A 3.12 fixed point number. */
typedef struct Fixed12 {
    short value;
} Fixed12;

struct AgxVertexElement;
struct sceVif1Packet;

typedef struct AglPs2BuildMeshInf {
    int f00;                                /* 0x00 */
    struct sceVif1Packet *packet;           /* 0x04 */
    char pad_08[0x18];
    const struct AgxVertexElement *uvElement;     /* 0x20 */
    const struct AgxVertexElement *normalElement; /* 0x24 */
    char pad_28[0xC];
    u32 numVerts;                           /* 0x34 */
    u32 numSent;                            /* 0x38 */
    int pad_3C;
    u32 vuAddress;                          /* 0x40 */
    u32 firstVert;                          /* 0x44 */
    u32 packetVerts;                        /* 0x48 */
} AglPs2BuildMeshInf;

/* VIF codes. */
#define VIF_STCYCL(wl, cl) (0x01000000 | ((wl) << 8) | (cl))
#define VIF_UNPACK_V4_16(address, count) ((address) | ((count) << 16) | 0x6D000000)

extern u32 aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(int microCode);

extern void CalcVertsInPacket__18AglPs2BuildMeshInfRUiUiUiUi(AglPs2BuildMeshInf *mesh, u32 *overlap,
    u32 minVerts, u32 stripOverlap, u32 packetSize);

extern void BuildAddPacketHeader__18AglPs2BuildMeshInfb(AglPs2BuildMeshInf *mesh, int first);
extern void sceVif1PkAddCode(struct sceVif1Packet *packet, u32 code);
extern void *sceVif1PkReserve(struct sceVif1Packet *packet, u32 words);

extern void ReadFixed2__H1Zt14ApeTFixedPoint4Zsi3i12b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01T3_v(
    AglPs2BuildMeshInf *mesh, const struct AgxVertexElement *element, u32 vert, Fixed12 *u, Fixed12 *v);

extern u32 ReadADC__18AglPs2BuildMeshInfUiUiRUi(AglPs2BuildMeshInf *mesh, u32 index, u32 vert, u32 *adc);
extern void AddVifCompressedXYZPacket__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *mesh);
extern void BuildEndPacket__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *mesh);

void BuildPacketSAC_FastProp__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *mesh)
{
    u32 overlap = 0;
    Fixed12 u;
    Fixed12 v;
    u32 adc;
    u32 size;
    u32 i;
    short *out;

    CalcVertsInPacket__18AglPs2BuildMeshInfRUiUiUiUi(mesh, &overlap, 3, 2,
        aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(2));
    mesh->vuAddress = 0x8000;
    BuildAddPacketHeader__18AglPs2BuildMeshInfb(mesh, 1);

    sceVif1PkAddCode(mesh->packet, VIF_STCYCL(1, 3));
    sceVif1PkAddCode(mesh->packet, VIF_UNPACK_V4_16(mesh->vuAddress, mesh->packetVerts));
    size = mesh->packetVerts * (4 * sizeof(short));
    out = sceVif1PkReserve(mesh->packet, size / sizeof(u32));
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

    AddVifCompressedXYZPacket__18AglPs2BuildMeshInf(mesh);
    BuildEndPacket__18AglPs2BuildMeshInf(mesh);

    mesh->numSent += mesh->packetVerts;
    mesh->firstVert += mesh->packetVerts;
    if (mesh->firstVert != mesh->numVerts) {
        /* The next packet repeats the last two vertices of the strip. */
        mesh->firstVert -= 2;
        mesh->firstVert += overlap;
    }
}
