/* OperaAlienVerse_Begin__Fv -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the alien verse: resets the object, clears the X position of its
 * matrix, scales the axes and stores the inverse matrix beside it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct OperaNode {
    int field_00;                   /* 0x00 */
    MATRIX4 matrix;                 /* 0x04 */
    MATRIX4 inverse;                /* 0x44 */
} OperaNode;

typedef struct OperaParams {
    int field_00;                   /* 0x00 */
    OperaNode *node;                /* 0x04 */
} OperaParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x0E];
    OperaParams *params;            /* 0x54 */
    char pad_58[0x18];
    int field_70;                   /* 0x70 */
} Moby;

extern Moby *D_L18_002141D0;
extern VEC4 G_OneVector;

extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void ScaleVec3(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void ScaleMatrix(MATRIX4 *out, const MATRIX4 *in, const VEC4 *scale)
{
    ScaleVec3(&out->row[0], &in->row[0], scale->x);
    ScaleVec3(&out->row[1], &in->row[1], scale->y);
    ScaleVec3(&out->row[2], &in->row[2], scale->z);
    CopyVec4(&out->row[3], &in->row[3]);
}

void OperaAlienVerse_Begin__Fv(void)
{
    OperaParams *params = D_L18_002141D0->params;
    OperaNode *node;
    MATRIX4 matrix;

    D_L18_002141D0->mode = 1;
    D_L18_002141D0->field_70 = 0;
    CopyMatrix(&matrix, &params->node->matrix);
    matrix.row[3].x = 0.0f;
    node = params->node;
    ScaleMatrix(&node->matrix, &matrix, &G_OneVector);
    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&node->inverse, &node->matrix);
}
