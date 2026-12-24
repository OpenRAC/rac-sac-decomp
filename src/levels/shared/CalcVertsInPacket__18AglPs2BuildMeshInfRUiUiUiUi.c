/* CalcVertsInPacket__18AglPs2BuildMeshInfRUiUiUiUi -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out how many vertices the next packet takes, moving the cut away from a strip
 * restart and keeping the count even.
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

extern int ReadADC__18AglPs2BuildMeshInfUiUiRUi(MeshInfo *mesh, u32 index, u32 vert, u32 *adc);

void CalcVertsInPacket__18AglPs2BuildMeshInfRUiUiUiUi(MeshInfo *mesh, u32 *overlap,
    u32 vertSize, u32 reserved, u32 packetSize)
{
    u32 maxVerts = (packetSize - 2) / vertSize - reserved;
    u32 remaining = mesh->numVerts - mesh->firstVert;
    u32 count;
    u32 last;
    u32 adc;

    *overlap = 0;
    count = remaining < maxVerts ? remaining : maxVerts;
    mesh->packetVerts = count;
    if (count != remaining) {
        last = count - 1;
        adc = 0;
        if (ReadADC__18AglPs2BuildMeshInfUiUiRUi(mesh, last, mesh->firstVert + last, &adc)) {
            mesh->packetVerts--;
            (*overlap)++;
            last = count - 2;
            if (ReadADC__18AglPs2BuildMeshInfUiUiRUi(mesh, last, mesh->firstVert + last, &adc)) {
                mesh->packetVerts--;
                (*overlap)++;
            }
        }
        if (mesh->packetVerts & 1) {
            *overlap = 0;
            mesh->packetVerts &= ~1;
        }
    }
}
