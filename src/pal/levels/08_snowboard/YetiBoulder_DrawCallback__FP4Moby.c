/* YetiBoulder_DrawCallback__FP4Moby -- 852 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the shadow of a yeti's falling boulder on the ground, and the boulder
 * itself in its last sixteen frames. The shadow is stretched along the slope,
 * so that it keeps its size seen from above, and gets darker during the first
 * twelve of the last fifty frames. As in the retail code, a part on the ground
 * that is too short leaves its direction unset, and the axis is stretched anyway.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct BoulderState {
    VEC3 velocity;                  /* 0x00 */
    VEC3 ground;                    /* 0x0C */
    VEC3 lastPos;                   /* 0x18 */
    VEC3 normal;                    /* 0x24 */
} BoulderState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    BoulderState *state;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern ApeGeomDef *D_L08_001F0824;
extern float sqrtf(float x);
extern unsigned int fptoui(float x);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *right, VEC3 *forward, const VEC3 *up);
extern void MatrixMul__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *a, const MATRIX3 *b);
extern void FakeShadow_Render__FP10ApeGeomDefP7MATRIX4Ui(ApeGeomDef *mesh, MATRIX4 *matrix, unsigned int color);
extern void GDEMESH_RenderTieMeshImmediate__FP7MATRIX4P10ApeGeomDefUiUibT4(MATRIX4 *matrix, ApeGeomDef *mesh, unsigned int a, unsigned int color, int b, int c);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float LengthSquaredXZ(const VEC3 *v)
{
    return v->x * v->x + v->z * v->z;
}

/* The part of a vector on the ground, brought to a length. No change when it is too short. */
static __inline__ void SetLengthXZ(VEC2 *out, const VEC3 *in, float length)
{
    float scale = LengthSquaredXZ(in);

    if (!(scale < 9.5367431640625e-07f)) {
        scale = length / sqrtf(scale);
        out->x = scale * in->x;
        out->y = scale * in->z;
    }
}

static __inline__ void LookUp(MATRIX3 *out, const VEC3 *up)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&out->right, &out->forward, up);
}

/* Makes an axis so long that its part on the ground has the length one. */
static __inline__ void Stretch(VEC3 *axis, VEC2 *flat)
{
    SetLengthXZ(flat, axis, 1.0f);
    ScaleBy(axis, 1.0f / (flat->x * axis->x + flat->y * axis->z));
}

void YetiBoulder_DrawCallback__FP4Moby(Moby *self)
{
    BoulderState *state = self->state;
    MATRIX4 matrix;
    MATRIX3 basis;
    VEC2 flatForward;
    VEC2 flatRight;
    unsigned int alpha;
    unsigned int color;
    float time;

    matrix = self->matrix;
    LookUp(&basis, &state->normal);
    Copy(&basis.up, &G_UpVector);
    Stretch(&basis.forward, &flatForward);
    Stretch(&basis.right, &flatRight);
    alpha = 128;
    time = self->timer - 38.0f;
    if (time > 0.0f) {
        float left = time / 12.0f;

        alpha = fptoui((1.0f - left) * 128.0f);
    }
    color = alpha << 24;
    MatrixMul__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&matrix, &matrix, &basis);
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    matrix.pos.w = 1.0f;
    Copy((VEC3 *)&matrix.pos, &state->ground);
    FakeShadow_Render__FP10ApeGeomDefP7MATRIX4Ui(D_L08_001F0824, &matrix, color);
    if (self->timer <= 16.0f)
        GDEMESH_RenderTieMeshImmediate__FP7MATRIX4P10ApeGeomDefUiUibT4(&self->matrix, D_L08_001F0824, 0, 0xFFFFFFFF, 1, 1);
}
