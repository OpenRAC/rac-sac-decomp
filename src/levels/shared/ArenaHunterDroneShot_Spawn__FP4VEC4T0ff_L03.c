/* ArenaHunterDroneShot_Spawn__FP4VEC4T0ff -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a hunter drone shot at a position, turned along a direction, and gives it
 * its speed and size and a random starting value below 10 for its timer.
 * The w component of the direction is copied and then replaced by zero, and those of
 * the first two axes are cleared twice.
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

typedef struct HunterDroneShotState {
    float speed;                    /* 0x00 */
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
    float field_0C;                 /* 0x0C */
    float field_10;                 /* 0x10 */
    float size;                     /* 0x14 */
    float startSize;                /* 0x18 */
    char pad_1C[0x80];
    int field_9C;                   /* 0x9C */
} HunterDroneShotState;

typedef struct Moby {
    char pad_00[0x58];
    HunterDroneShotState *state;    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;

extern int rand(void);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix,
                                                unsigned char flags);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void ClearAxisW(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

static __inline__ float RandomFloat(float range)
{
    return (float)rand() * 4.65661287e-10f * range;
}

Moby *ArenaHunterDroneShot_Spawn__FP4VEC4T0ff(VEC4 *pos, VEC4 *direction, float speed, float size)
{
    MATRIX4 matrix;
    Moby *shot;

    BuildBasis(&matrix, direction, &G_UpVector);
    matrix.pos.w = 1.0f;
    matrix.pos.x = pos->x;
    matrix.pos.y = pos->y;
    matrix.pos.z = pos->z;
    ClearAxisW(&matrix);
    shot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x4C2C922C, 0x4C2C922C, &matrix, 0);
    if (shot != 0) {
        HunterDroneShotState *state = shot->state;

        shot->timer = RandomFloat(10.0f);
        state->field_9C = 0;
        state->field_04 = 0.0f;
        state->field_08 = 0.0f;
        state->field_0C = 0.0f;
        state->field_10 = 0.0f;
        state->size = size;
        state->startSize = size;
        state->speed = speed;
    }
    return shot;
}
