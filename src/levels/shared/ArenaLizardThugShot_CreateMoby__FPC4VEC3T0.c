/* ArenaLizardThugShot_CreateMoby__FPC4VEC3T0 -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a thug's shot at a position, turned along a direction, and makes the shot
 * its own owner for the moment.
 * The w components of the first two axes are cleared twice.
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

typedef struct LizardThugShotContent {
    struct Moby *owner;             /* 0x00 */
} LizardThugShotContent;

typedef struct Moby {
    char pad_00[0x58];
    LizardThugShotContent *content; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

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

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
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

Moby *ArenaLizardThugShot_CreateMoby__FPC4VEC3T0(const VEC3 *pos, const VEC3 *direction)
{
    MATRIX4 matrix;
    Moby *shot;

    matrix.forward.x = direction->x;
    matrix.forward.y = direction->y;
    matrix.forward.z = direction->z;
    BuildBasis(&matrix, &G_UpVector);
    matrix.pos.x = pos->x;
    matrix.pos.y = pos->y;
    matrix.pos.z = pos->z;
    matrix.pos.w = 1.0f;
    ClearAxisW(&matrix);
    shot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x078327D7, 0x078327D7, &matrix, 0);
    if (shot != 0) {
        shot->content->owner = shot;
    }
    return shot;
}
