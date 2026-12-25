/* WaitressTray_UpdateMatrix__FP4MobyPC7MATRIX4 -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the tray in the waitress's hand and every drink at its spot on it.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    struct TrayState *state; /* 0x58 */
} Moby;

typedef struct TrayState {
    Moby *drinks[4]; /* 0x00 */
    char pad_10;
    unsigned char next; /* 0x11 */
    char pad_12[2];
    float angle; /* 0x14 */
} TrayState;

extern const VEC3 D_L13_0025FA88[4];

extern float sqrtf(float x);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_MakeTranslateMat__FP7MATRIX4PC4VEC3(MATRIX4 *out, const VEC3 *offset);

extern void VEC_ConstructRotXMat4__FP7MATRIX4f(MATRIX4 *out, float angle);
extern void VEC_ConstructRotZMat4__FP7MATRIX4f(MATRIX4 *out, float angle);

static __inline__ void Normalize(VEC4 *out, const VEC4 *in)
{
    float inv = 1.0f / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* The fourth column of a rigid transform. */
static __inline__ void ResetColumnW(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void WaitressTray_UpdateMatrix__FP4MobyPC7MATRIX4(Moby *self, const MATRIX4 *hand)
{
    TrayState *state = self->state;
    MATRIX4 flip;
    MATRIX4 turn;
    MATRIX4 grip;
    int i;

    VEC_ConstructRotXMat4__FP7MATRIX4f(&flip, 3.14159274f);
    VEC_ConstructRotZMat4__FP7MATRIX4f(&turn, state->angle);
    Normalize(&grip.forward, &hand->forward);
    Normalize(&grip.up, &hand->up);
    Normalize(&grip.right, &hand->right);
    Copy3(&grip.pos, &hand->pos);
    ResetColumnW(&grip);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&turn, &turn, &flip);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&self->matrix, &turn, &grip);
    ResetColumnW(&self->matrix);
    for (i = 0; i < 4; i++) {
        Moby *drink = state->drinks[i];

        if (drink != 0) {
            MATRIX4 offset;

            VEC_MakeTranslateMat__FP7MATRIX4PC4VEC3(&offset, &D_L13_0025FA88[i]);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&drink->matrix, &offset, &self->matrix);
            ResetColumnW(&drink->matrix);
        }
    }
}
