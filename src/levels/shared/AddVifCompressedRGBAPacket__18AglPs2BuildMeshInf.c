/* AddVifCompressedRGBAPacket__18AglPs2BuildMeshInf -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the vertex colours of a mesh to its VIF packet, as 16-bit colours if
 * the alpha of every vertex allows it and as 32-bit colours otherwise.
 */

typedef unsigned int u32;

struct sceVif1Packet;
struct AgxVertexElement;

typedef struct AglPs2BuildMeshInf {
    void *p00;
    struct sceVif1Packet *packet; /* 0x04 */
    char pad_08[0x14];
    const struct AgxVertexElement *colorElement; /* 0x1C */
    char pad_20[0x1D];
    unsigned char flags; /* 0x3D, bit 0: colours may be compressed */
    char pad_3E[2];
    unsigned int vuAddress;   /* 0x40 */
    unsigned int firstVertex; /* 0x44 */
    unsigned int vertexCount; /* 0x48 */
} AglPs2BuildMeshInf;

extern void sceVif1PkAddCode(struct sceVif1Packet *packet, u32 code);
extern void *sceVif1PkReserve(struct sceVif1Packet *packet, u32 words);
extern void ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUi(AglPs2BuildMeshInf *self, const struct AgxVertexElement *element, unsigned int vertex, unsigned int *color);
extern void ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUs(AglPs2BuildMeshInf *self, const struct AgxVertexElement *element, unsigned int vertex, unsigned short *color);

/* The count field of an unpack code, with the flag for unsigned data. */
static __inline__ u32 UnpackCount(u32 count)
{
    return (count << 16) | 0x4000;
}

void AddVifCompressedRGBAPacket__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self)
{
    int compress = self->flags & 1;

    {
        unsigned int i;

        for (i = 0; i < self->vertexCount; i++) {
            unsigned int color;

            ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUi(self, self->colorElement, self->firstVertex + i, &color);
            if ((color >> 24) > 2 && (color >> 24) < 128) {
                compress = 0;
                break;
            }
        }
    }
    if (compress) {
        unsigned short *out;
        unsigned int i;

        sceVif1PkAddCode(self->packet, (self->vuAddress + 1) | UnpackCount(self->vertexCount) | 0x6F000000);
        out = sceVif1PkReserve(self->packet, (self->vertexCount * 2 + 3) >> 2);
        for (i = 0; i < self->vertexCount; i++) {
            unsigned short color;

            ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUs(self, self->colorElement, self->firstVertex + i, &color);
            *out++ = color;
        }
    } else {
        unsigned int *out;
        unsigned int i;

        sceVif1PkAddCode(self->packet, (self->vuAddress + 1) | UnpackCount(self->vertexCount) | 0x6E000000);
        out = sceVif1PkReserve(self->packet, self->vertexCount * 4 >> 2);
        for (i = 0; i < self->vertexCount; i++) {
            unsigned int color;

            ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUi(self, self->colorElement, self->firstVertex + i, &color);
            *out++ = color;
        }
    }
}
