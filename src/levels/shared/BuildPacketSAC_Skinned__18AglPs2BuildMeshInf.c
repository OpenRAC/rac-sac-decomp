/* BuildPacketSAC_Skinned__18AglPs2BuildMeshInf -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds one VU1 packet of a skinned mesh: texture coordinates with the first
 * bone and its weight, then normals with the strip restart bit and the second
 * bone, then positions.
 *
 * Adapted from rac-sac-decomp src/levels/shared/BuildPacketSAC_LitProp__18AglPs2BuildMeshInf.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;

/* Fixed point numbers, 3.12 and 0.15. */
typedef struct Fixed12 {
    short value;
} Fixed12;

typedef struct Fixed15 {
    short value;
} Fixed15;

struct AgxVertexElement;
struct sceVif1Packet;

typedef struct MeshInfo {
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
} MeshInfo;

/* VIF codes. */
#define VIF_STCYCL(wl, cl) (0x01000000 | ((wl) << 8) | (cl))
#define VIF_UNPACK_V4_16(address, count) ((address) | ((count) << 16) | 0x6D000000)
#define VIF_UNPACK_V3_16(address, count) ((address) | ((count) << 16) | 0x69000000)


extern u32 aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(int microCode);

extern void CalcVertsInPacket__18AglPs2BuildMeshInfRUiUiUiUi(MeshInfo *mesh, u32 *overlap,
    u32 minVerts, u32 stripOverlap, u32 packetSize);

extern void BuildAddPacketHeader__18AglPs2BuildMeshInfb(MeshInfo *mesh, int first);
extern void sceVif1PkAddCode(struct sceVif1Packet *packet, u32 code);
extern void *sceVif1PkReserve(struct sceVif1Packet *packet, u32 words);

extern void ReadFixed2__H1Zt14ApeTFixedPoint4Zsi3i12b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01T3_v(
    MeshInfo *mesh, const struct AgxVertexElement *element, u32 vert, Fixed12 *u, Fixed12 *v);

extern void ReadADC__18AglPs2BuildMeshInfUiUiRUi(MeshInfo *mesh, u32 index, u32 vert, u32 *adc);

extern void ReadFixed3__H1Zt14ApeTFixedPoint4Zsi0i15b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01N23_v(
    MeshInfo *mesh, const struct AgxVertexElement *element, u32 vert, Fixed15 *x, Fixed15 *y, Fixed15 *z);

extern void AddVifCompressedXYZPacket__18AglPs2BuildMeshInf(MeshInfo *mesh);
extern void BuildEndPacket__18AglPs2BuildMeshInf(MeshInfo *mesh);
extern void ReadBones__18AglPs2BuildMeshInfUiUiRPUcT3(MeshInfo *mesh, u32 index, u32 vert,
    unsigned char **bones, unsigned char **weights);

static __inline__ void Put(short **out, unsigned short value)
{
    *(*out)++ = value;
}

void BuildPacketSAC_Skinned__18AglPs2BuildMeshInf(MeshInfo *mesh)
{
    u32 overlap = 0;
    Fixed12 u;
    Fixed12 v;
    unsigned char *bones;
    unsigned char *weights;
    Fixed15 x;
    Fixed15 y;
    Fixed15 z;
    u32 adc;
    unsigned char *normalBones;
    unsigned char *normalWeights;
    u32 size;
    u32 i;
    short *out;

    CalcVertsInPacket__18AglPs2BuildMeshInfRUiUiUiUi(mesh, &overlap, 3, 2,
        aglPs2VU1GetPacketSize__F18AglPs2VU1MicroCode(7));
    mesh->vuAddress = 0x8000;
    BuildAddPacketHeader__18AglPs2BuildMeshInfb(mesh, 1);

    sceVif1PkAddCode(mesh->packet, VIF_STCYCL(1, 3));
    sceVif1PkAddCode(mesh->packet, VIF_UNPACK_V3_16(mesh->vuAddress, mesh->packetVerts));
    out = sceVif1PkReserve(mesh->packet,
        (mesh->packetVerts * (3 * sizeof(short)) + sizeof(u32) - 1) / sizeof(u32));
    bones = 0;
    weights = 0;
    for (i = 0; i < mesh->packetVerts; i++) {
        int skin;

        ReadFixed2__H1Zt14ApeTFixedPoint4Zsi3i12b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01T3_v(
            mesh, mesh->uvElement, mesh->firstVert + i, &u, &v);
        ReadBones__18AglPs2BuildMeshInfUiUiRPUcT3(mesh, i, mesh->firstVert + i, &bones, &weights);
        skin = ((weights[0] & 0xFE) << 7) | (bones[0] << 2);
        Put(&out, u.value);
        Put(&out, v.value);
        Put(&out, skin);
    }

    sceVif1PkAddCode(mesh->packet, VIF_UNPACK_V4_16(mesh->vuAddress + 1, mesh->packetVerts));
    size = mesh->packetVerts * (4 * sizeof(short));
    out = sceVif1PkReserve(mesh->packet, size / sizeof(u32));
    normalBones = 0;
    normalWeights = 0;
    adc = 0;
    for (i = 0; i < mesh->packetVerts; i++) {
        ReadFixed3__H1Zt14ApeTFixedPoint4Zsi0i15b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01N23_v(
            mesh, mesh->normalElement, mesh->firstVert + i, &x, &y, &z);
        ReadADC__18AglPs2BuildMeshInfUiUiRUi(mesh, i, mesh->firstVert + i, &adc);
        ReadBones__18AglPs2BuildMeshInfUiUiRPUcT3(mesh, i, mesh->firstVert + i,
            &normalBones, &normalWeights);
        Put(&out, x.value);
        Put(&out, y.value);
        Put(&out, z.value);
        Put(&out, adc | (normalBones[1] << 2));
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
