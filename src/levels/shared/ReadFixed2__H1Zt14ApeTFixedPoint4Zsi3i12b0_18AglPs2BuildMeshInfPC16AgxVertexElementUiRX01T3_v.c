/* ReadFixed2__H1Zt14ApeTFixedPoint4Zsi3i12b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01T3_v -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Locates the vertex at the given index in the PS2 build mesh data and stores
 * its two coordinates as fixed-point values with twelve fraction bits. The
 * source is either two floats or two packed 16-bit values.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ReadFixed3__H1Zt14ApeTFixedPoint4Zsi0i15b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01N23_v.c.
 */

struct AglPs2Stride {
    char pad_00[4];
    unsigned short stride;          /* 0x04 */
};

struct AglPs2BuildMeshInf {
    char pad_00[8];
    char *base;                     /* 0x08 */
    unsigned short *indices;        /* 0x0C */
    char pad_10[4];
    struct AglPs2Stride *strideInf; /* 0x14 */
};

struct AgxVertexElement {
    char pad_00[4];
    int format;                     /* 0x04 */
    unsigned char offset;           /* 0x08 */
};

typedef struct Float2 {
    float x, y;
} Float2;

extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);

void ReadFixed2__H1Zt14ApeTFixedPoint4Zsi3i12b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01T3_v(struct AglPs2BuildMeshInf *self,
                                                                 const struct AgxVertexElement *element,
                                                                 unsigned int index, short *x, short *y)
{
    void *p;

    p = ApePtrAdd__H1Zv_PX01Ui_PX01(self->base,
                                    (self->strideInf->stride & 0x7FFF) * (self->indices[index] & 0x7FFF) +
                                        element->offset);
    switch (element->format) {
    case 1:
        *x = (short)(((float *)p)[0] * 4095.0f);
        *y = (short)(((float *)p)[1] * 4095.0f);
        break;
    case 14: {
        const short *s = p;
        Float2 v;

        v = (Float2){s[0] * (1.0f / 4095.0f), s[1] * (1.0f / 4095.0f)};
        *x = (short)(v.x * 4095.0f);
        *y = (short)(v.y * 4095.0f);
        break;
    }
    }
}
