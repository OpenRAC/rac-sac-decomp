/* Reflect__26ArenaLizardThugShotContentP4MobyPC4VEC3N22 -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bounces the shot off a surface: mirrors its flight direction, rebuilds its
 * orientation and moves it one step on, or vaporizes it when no direction is left.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct ShotContentVTable {
    char pad_00[0x10];
    short vaporizeOffset; /* 0x10 */
    short pad_12;
    void (*vaporize)(void *self, Moby *moby); /* 0x14 */
} ShotContentVTable;

typedef struct ArenaLizardThugShotContent {
    int unk_00; /* 0x00 */
    ShotContentVTable *vtable; /* 0x04 */
} ArenaLizardThugShotContent;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void VEC_Reflect__FP4VEC3PC4VEC3T1(VEC4 *out, const VEC4 *in, const VEC3 *normal);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddTo(VEC4 *v, const VEC4 *delta)
{
    v->x += delta->x;
    v->y += delta->y;
    v->z += delta->z;
}

/* Scales a vector to length one; fails when it is too short to have a direction. */
static __inline__ unsigned char TryNormalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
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

/* Rebuilds the side and up axes of a matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

void Reflect__26ArenaLizardThugShotContentP4MobyPC4VEC3N22(ArenaLizardThugShotContent *self, Moby *moby,
                                                           const VEC3 *normal, const VEC3 *hitPos,
                                                           const VEC3 *velocity)
{
    VEC_Reflect__FP4VEC3PC4VEC3T1(&moby->matrix.forward, &moby->matrix.forward, normal);
    if (TryNormalize(&moby->matrix.forward)) {
        BuildBasis(&moby->matrix, &G_UpVector);
        AddTo(&moby->matrix.pos, &moby->matrix.forward);
        self->unk_00 = 0;
    } else {
        self->vtable->vaporize((char *)self + self->vtable->vaporizeOffset, moby);
    }
}
