/* ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUs -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Locates the vertex at the given index in the PS2 build mesh data and, when the
 * element is a four-byte colour, packs it into 16 bits, five per channel and one of alpha.
 * Adapted from rac-sac-decomp
 * src/levels/shared/ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23.c.
 */

typedef struct AglPs2Stride {
    char pad_00[4];
    unsigned short stride;      /* 0x04 */
} AglPs2Stride;

typedef struct AglPs2BuildMeshInf {
    char pad_00[8];
    char *base;                 /* 0x08 */
    unsigned short *indices;    /* 0x0C */
    char pad_10[4];
    AglPs2Stride *strideInf;    /* 0x14 */
} AglPs2BuildMeshInf;

typedef struct AgxVertexElement {
    int usage;                  /* 0x00 */
    int format;                 /* 0x04 */
    unsigned char offset;       /* 0x08 */
} AgxVertexElement;

extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);

void ReadRGBA__18AglPs2BuildMeshInfPC16AgxVertexElementUiRUs(AglPs2BuildMeshInf *self,
                                                            const AgxVertexElement *element,
                                                            unsigned int index, unsigned short *color)
{
    const unsigned char *p;

    p = ApePtrAdd__H1Zv_PX01Ui_PX01(self->base,
                                    (self->strideInf->stride & 0x7FFF) * (self->indices[index] & 0x7FFF) +
                                        element->offset);
    if (element->format == 5) {
        *color = ((p[0] + 8) >> 4) | (((p[1] + 8) >> 4) << 5) | (((p[2] + 8) >> 4) << 10) |
                 (((p[3] + 1) >> 8) << 15);
    }
}
