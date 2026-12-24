/* Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a flashlight: keeps its matrix scaled to the size of the beam, and
 * the inverse that takes world points into the beam's unit space.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    float m[3][4];
} MATRIX43;

typedef struct FlashlightParams {
    char pad_00[4];
    VEC3 scale;                         /* 0x04 */
    VEC3 inverseScale;                  /* 0x10 */
} FlashlightParams;

typedef struct Flashlight {
    MATRIX4 matrix;                     /* 0x00 */
    MATRIX43 inverse;                   /* 0x40 */
    const FlashlightParams *params;     /* 0x70 */
} Flashlight;

extern void VEC_CopyMat__FP7MATRIX4PC8MATRIX43(MATRIX4 *out, const MATRIX43 *in);
extern void VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(MATRIX43 *out, const MATRIX43 *in, int hint);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void MatrixMulAssign__FP8MATRIX4317MatrixOpScaleEnumfff(MATRIX43 *m, int op, float x, float y, float z);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX43 *in)
{
    VEC_CopyMat__FP7MATRIX4PC8MATRIX43(out, in);
    out->row[0].w = 0.0f;
    out->row[1].w = 0.0f;
    out->row[2].w = 0.0f;
    out->row[3].w = 1.0f;
}

static __inline__ void ScaleBefore(MATRIX4 *m, const VEC3 *v)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, m, v->x, v->y, v->z);
}

static __inline__ void ScaleAfter(MATRIX43 *m, const VEC3 *v)
{
    MatrixMulAssign__FP8MATRIX4317MatrixOpScaleEnumfff(m, 0, v->x, v->y, v->z);
}

void Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(Flashlight *self, const MATRIX43 *matrix)
{
    const FlashlightParams *params = self->params;

    CopyMatrix(&self->matrix, matrix);
    VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(&self->inverse, matrix, 0);
    ScaleBefore(&self->matrix, &params->scale);
    ScaleAfter(&self->inverse, &params->inverseScale);
}
