/* ReadFixed3__H1Zt14ApeTFixedPoint4Zsi0i15b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01N23_v -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Locates the vertex at the given index in the PS2 build mesh data and, when
 * the element is a three-float format, stores its x, y and z as scaled
 * 16-bit fixed-point values.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23.c.
 */

struct AglPs2BuildMeshInf;
struct AgxVertexElement;

struct AglPs2Stride {
    char pad_00[4];
    unsigned short stride;  /* 0x04 */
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
    int format;             /* 0x04 */
    unsigned char offset;   /* 0x08 */
};

extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);

void ReadFixed3__H1Zt14ApeTFixedPoint4Zsi0i15b0_18AglPs2BuildMeshInfPC16AgxVertexElementUiRX01N23_v(struct AglPs2BuildMeshInf *self,
                                                                 const struct AgxVertexElement *element,
                                                                 unsigned int index, short *x, short *y,
                                                                 short *z)
{
    float *p;

    p = ApePtrAdd__H1Zv_PX01Ui_PX01(self->base,
                                    (self->strideInf->stride & 0x7FFF) * (self->indices[index] & 0x7FFF) +
                                        element->offset);
    if (element->format == 2) {
        *x = (short)(p[0] * 32767.0f);
        *y = (short)(p[1] * 32767.0f);
        *z = (short)(p[2] * 32767.0f);
    }
}
