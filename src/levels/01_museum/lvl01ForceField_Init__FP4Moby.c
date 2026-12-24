/* lvl01ForceField_Init__FP4Moby -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the texture scrolling of the force field and builds its box trigger from
 * the matrix of the moby, moved to the middle of the field and scaled to its size.
 * The w component of the position is set to 1 and then overwritten by the copy of the
 * position; the retail code contains both stores.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Trigger {
    int field_00;                   /* 0x00 */
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
    char pad_84[4];
    unsigned char shape;            /* 0x88 */
} Trigger;

typedef struct ForceFieldState {
    float scrollU[2];               /* 0x00 */
    float scrollV[2];               /* 0x08 */
    float overlayU;                 /* 0x10 */
    float overlayV;                 /* 0x14 */
    Trigger trigger;                /* 0x18 */
} ForceFieldState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ForceFieldState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

extern const VEC3 D_L01_002A88A8;

extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *dst, const MATRIX4 *src);

static __inline__ void ScaleAxis(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void BuildScaled(MATRIX4 *out, const MATRIX4 *in, const VEC3 *scale)
{
    out->right.w = 0.0f;
    out->up.w = 0.0f;
    out->forward.w = 0.0f;
    out->pos.w = 1.0f;
    ScaleAxis(&out->right, &in->right, scale->x);
    ScaleAxis(&out->up, &in->up, scale->y);
    ScaleAxis(&out->forward, &in->forward, scale->z);
    CopyVec4(&out->pos, &in->pos);
}

int lvl01ForceField_Init__FP4Moby(Moby *self)
{
    ForceFieldState *state = self->state;
    MATRIX4 matrix;
    VEC3 scale;

    state->scrollU[0] = 0.0f;
    state->scrollV[0] = 0.0f;
    state->scrollU[1] = 0.0f;
    state->scrollV[1] = 0.0f;
    state->overlayU = 0.0f;
    state->overlayV = 0.0f;

    matrix = self->matrix;
    scale = D_L01_002A88A8;
    matrix.pos.x = matrix.pos.x + matrix.up.x * 3.0f - matrix.right.x * -2.5f;
    matrix.pos.y = matrix.pos.y + matrix.up.y * 3.0f - matrix.right.y * -2.5f;
    matrix.pos.z = matrix.pos.z + matrix.up.z * 3.0f - matrix.right.z * -2.5f;

    BuildScaled(&state->trigger.localToWorld, &matrix, &scale);
    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&state->trigger.worldToLocal,
                                          &state->trigger.localToWorld);
    state->trigger.shape = 0;
    return 1;
}
