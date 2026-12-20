/* ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Locates the vertex at the given index in the PS2 build mesh data and, when
 * the element is a three-float format, copies its x, y and z out.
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

void ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(struct AglPs2BuildMeshInf *self,
                                                                 const struct AgxVertexElement *element,
                                                                 unsigned int index, float *x, float *y,
                                                                 float *z)
{
    float *p;

    p = ApePtrAdd__H1Zv_PX01Ui_PX01(self->base,
                                    (self->strideInf->stride & 0x7FFF) * (self->indices[index] & 0x7FFF) +
                                        element->offset);
    if (element->format == 2) {
        *x = p[0];
        *y = p[1];
        *z = p[2];
    }
}
