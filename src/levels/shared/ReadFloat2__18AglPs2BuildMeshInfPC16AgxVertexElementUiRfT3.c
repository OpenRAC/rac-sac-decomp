/* ReadFloat2__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfT3 -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Locates the vertex at the given index in the PS2 build mesh data and copies its
 * two floats out; the one format that is not supported gives fixed values and logs
 * a message once.
 */

struct ApeLog;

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

extern signed char D_FE_00226511;                                   /* set once the message was logged */
extern struct ApeLog D_FE_00129BB8;
extern const char D_FE_0012BFC8[];
extern const char D_FE_0012C020[];

extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void ReadFloat2__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfT3(struct AglPs2BuildMeshInf *self,
    const struct AgxVertexElement *element, unsigned int index, float *x, float *y)
{
    unsigned int vert = self->indices[index] & 0x7FFF;
    float *p;

    p = ApePtrAdd__H1Zv_PX01Ui_PX01(self->base,
                                    (self->strideInf->stride & 0x7FFF) * vert + element->offset);
    switch (element->format) {
    case 14:
        *x = 0.1234f;
        *y = 0.9876f;
        if (!D_FE_00226511) {
            D_FE_00226511 = 1;
            Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012BFC8, 0xF5, D_FE_0012C020);
        }
        break;
    case 1:
        *x = p[0];
        *y = p[1];
        break;
    }
}
