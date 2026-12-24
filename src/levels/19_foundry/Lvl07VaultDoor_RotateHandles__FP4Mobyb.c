/* Lvl07VaultDoor_RotateHandles__FP4Mobyb -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Speeds the handles of the vault door up, or slows them down until they stand
 * still, and turns them about their axis.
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

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct Moby Moby;

typedef struct VaultDoorParams {
    char pad_00[0x4];
    Moby *handles;                  /* 0x04 */
} VaultDoorParams;

typedef struct VaultDoorState {
    char pad_00[0x6C];
    float handleSpeed;              /* 0x6C */
} VaultDoorState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    VaultDoorParams *params;        /* 0x54 */
    VaultDoorState *state;          /* 0x58 */
};

extern float sqrtf(float x);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Makes the axes unit length and perpendicular again, keeping forward. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

void Lvl07VaultDoor_RotateHandles__FP4Mobyb(Moby *self, int slowDown)
{
    VaultDoorParams *params = self->params;
    VaultDoorState *state = self->state;
    MATRIX3 rotation;

    if (slowDown) {
        state->handleSpeed -= 0.01f;
        if (state->handleSpeed < 0.0f) {
            state->handleSpeed = 0.0f;
            return;
        }
    } else if (state->handleSpeed < 0.4f) {
        state->handleSpeed += 0.05f;
        if (state->handleSpeed > 0.4f) {
            state->handleSpeed = 0.4f;
        }
    }
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (const VEC3 *)&params->handles->matrix.forward,
        state->handleSpeed);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&params->handles->matrix, &params->handles->matrix,
        &rotation);
    Orthonormalize(&params->handles->matrix);
}
