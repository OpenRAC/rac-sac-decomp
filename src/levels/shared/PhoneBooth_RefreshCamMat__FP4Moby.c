/* PhoneBooth_RefreshCamMat__FP4Moby -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the booth's camera: it looks back at the booth from a few units in front of
 * it and slightly above. The original also rotates the camera about its right axis by
 * an angle of zero, which changes nothing.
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

typedef struct PhoneBoothState {
    char pad_00[0x8];
    MATRIX4 camera;                 /* 0x08 */
} PhoneBoothState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    PhoneBoothState *state;         /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

static __inline__ void RotateAround(MATRIX4 *m, const VEC4 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(m, axis->x, axis->y, axis->z, angle);
}

/* Completes an upright matrix from its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

void PhoneBooth_RefreshCamMat__FP4Moby(Moby *self)
{
    PhoneBoothState *state = self->state;

    Negate(&state->camera.forward, &self->matrix.forward);
    state->camera.forward.w = 0.0f;
    BuildBasis(&state->camera, &G_UpVector);
    Copy3(&state->camera.pos, &self->matrix.pos);
    state->camera.pos.w = 1.0f;
    RotateAround(&state->camera, &state->camera.right, 0.0f);
    AddScaled(&state->camera.pos, &state->camera.forward, -3.0f);
    AddScaled(&state->camera.pos, &self->matrix.up, 0.5f);
}
