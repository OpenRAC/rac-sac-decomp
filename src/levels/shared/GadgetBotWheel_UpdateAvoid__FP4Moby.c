/* GadgetBotWheel_UpdateAvoid__FP4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the wheel's navigation avoid box to its support moby: the support's
 * matrix scaled to the size of the box, and the inverse of that matrix.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct WheelState {
    char pad_00[0x10];
    Moby *support;              /* 0x10 */
    char pad_14[4];
    MATRIX4 localToWorld;       /* 0x18 */
    MATRIX4 worldToLocal;       /* 0x58 */
} WheelState;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    WheelState *state;          /* 0x58 */
};

extern VEC3 D_L04_002CCFF8;
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *m);

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

void GadgetBotWheel_UpdateAvoid__FP4Moby(Moby *self)
{
    WheelState *state = self->state;
    Moby *support = state->support;

    if (support != 0) {
        Scale(&state->localToWorld.right, &support->matrix.right, D_L04_002CCFF8.x);
        Scale(&state->localToWorld.up, &support->matrix.up, D_L04_002CCFF8.y);
        Scale(&state->localToWorld.forward, &support->matrix.forward, D_L04_002CCFF8.z);
        Copy(&state->localToWorld.pos, &support->matrix.pos);
        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&state->worldToLocal, &state->localToWorld);
    }
}
