/* Reflect__25ArenaSpiderbotShotContentP4MobyPC4VEC3N22 -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bounces a spiderbot shot off a surface: reports the miss to the spiderbot that fired it,
 * reflects the shot's direction, rebuilds its matrix and moves it one step on. A shot
 * whose direction vanishes is vaporized.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x24];
    unsigned int flags;             /* 0x64 */
} Moby;

struct ArenaSpiderbotShotContent;

typedef struct ShotContentVtable {
    char pad_00[0x10];
    short vaporizeOffset;           /* 0x10 */
    short pad_12;
    void (*vaporize)(void *self, Moby *moby); /* 0x14 */
} ShotContentVtable;

typedef struct ArenaSpiderbotShotContent {
    Moby *shooter;                  /* 0x00 */
    const ShotContentVtable *vtable; /* 0x04 */
    char pad_08[0x7C];
    unsigned char field_84;         /* 0x84 */
} ArenaSpiderbotShotContent;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void ArenaSpiderBot_ModAccuracy__FP4MobyUib(Moby *moby, unsigned int which, int hit);
extern void VEC_Reflect__FP4VEC3PC4VEC3T1(VEC3 *out, const VEC3 *input, const VEC3 *normal);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ int TryNormalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

void Reflect__25ArenaSpiderbotShotContentP4MobyPC4VEC3N22(ArenaSpiderbotShotContent *self, Moby *moby, const VEC3 *normal, const VEC3 *point, const VEC3 *velocity)
{
    unsigned char valid;

    if (self->shooter != 0 && (self->shooter->flags & 1)) {
        ArenaSpiderBot_ModAccuracy__FP4MobyUib(self->shooter, self->field_84 != 0, 0);
    }
    VEC_Reflect__FP4VEC3PC4VEC3T1((VEC3 *)&moby->matrix.forward, (const VEC3 *)&moby->matrix.forward, normal);
    valid = TryNormalize((VEC3 *)&moby->matrix.forward);
    if (valid) {
        BuildBasis(&moby->matrix, &G_UpVector);
        AddTo((VEC3 *)&moby->matrix.pos, (const VEC3 *)&moby->matrix.forward);
        self->shooter = 0;
    } else {
        self->vtable->vaporize((char *)self + self->vtable->vaporizeOffset, moby);
    }
}
