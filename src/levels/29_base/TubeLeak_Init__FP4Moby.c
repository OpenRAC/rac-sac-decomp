/* TubeLeak_Init__FP4Moby -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a leak of the glass tube up: moves it to 0.7 units inside the wall behind
 * it, turns it along the normal of the wall, clears its state and the flag of a
 * burst tube, and places its glow 0.2 units in front of the leak. A leak without
 * its target, the moby where its water lands, or with no wall behind it, is
 * refused.
 * The retail code also flattens the normal to the horizontal, scales it to one
 * unit and never reads the result.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

struct Moby;

typedef struct TubeLeakParams {
    struct Moby *target;            /* 0x00 */
} TubeLeakParams;

typedef struct SoundHandle {
    unsigned int value;             /* 0x00 */
} SoundHandle;

typedef struct TubeLeakState {
    char pad_00[0x10];
    float field_10;                 /* 0x10 */
    SoundHandle leakSound;          /* 0x14 */
    char pad_18[8];
    unsigned char closed;           /* 0x20 */
    char pad_21[0xF];
    VEC3 glowPos;                   /* 0x30 */
    unsigned char field_3C;         /* 0x3C */
} TubeLeakState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    TubeLeakParams *params;         /* 0x54 */
    TubeLeakState *state;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

extern const VEC3 G_UpVector;
extern SoundHandle G_invalidSoundHandle;

/* Set once a tube has burst. */
extern unsigned char D_L29_0027F898;

extern float sqrtf(float x);

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ void SetVector(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

/* Moves a point along a direction. */
static __inline__ void Advance(VEC4 *out, const VEC3 *dir, float distance)
{
    out->x += dir->x * distance;
    out->y += dir->y * distance;
    out->z += dir->z * distance;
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

/* Completes a matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->row[0], up, &m->row[2]);
    m->row[0].w = 0.0f;
    Normalize(&m->row[0]);
    Cross(&m->row[1], (const VEC3 *)&m->row[2], &m->row[0]);
    m->row[1].w = 0.0f;
}

/* The horizontal part of a direction. */
static __inline__ void Flatten(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = 0.0f;
    out->z = in->z;
}

/* Scales the horizontal part of a vector to one unit. */
static __inline__ void NormalizeFlat(VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->z * v->z);

    v->x = inv * v->x;
    v->z = inv * v->z;
}

/* The point at a distance from another one along a direction. */
static __inline__ void Offset(VEC3 *out, const VEC4 *pos, const VEC4 *dir, float distance)
{
    out->x = pos->x + dir->x * distance;
    out->y = pos->y + dir->y * distance;
    out->z = pos->z + dir->z * distance;
}

int TubeLeak_Init__FP4Moby(Moby *self)
{
    TubeLeakParams *params = self->params;
    TubeLeakState *state = self->state;
    VEC3 dir;
    CollSurfaceInfo info;
    VEC3 flat;
    float distance;

    if (params->target == 0) {
        return 0;
    }
    Negate(&dir, &self->matrix.row[2]);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &info, (const VEC3 *)&self->matrix.row[3], &dir, 100.0f, 0x229, 0x200, 0, 0)) {
        Advance(&self->matrix.row[3], &dir, distance);
        SetVector(&self->matrix.row[2], info.normal.x, info.normal.y, info.normal.z);
        Advance(&self->matrix.row[3], (const VEC3 *)&self->matrix.row[2], -0.7f);
        BuildBasis(&self->matrix, &G_UpVector);
    } else {
        return 0;
    }

    state->field_10 = 0.0f;
    state->field_3C = 0;
    state->closed = 0;
    state->leakSound = G_invalidSoundHandle;

    Flatten(&flat, &self->matrix.row[2]);
    NormalizeFlat(&flat);
    Offset(&state->glowPos, &self->matrix.row[3], &self->matrix.row[2], 0.2f);
    self->timer = 0.0f;
    D_L29_0027F898 = 0;
    return 1;
}
