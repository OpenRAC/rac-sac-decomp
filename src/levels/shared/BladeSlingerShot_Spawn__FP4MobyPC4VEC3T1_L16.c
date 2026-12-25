/* BladeSlingerShot_Spawn__FP4MobyPC4VEC3T1 -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a blade slinger's shot at a point, turned upright along its
 * direction, and hands it its owner and direction. Returns the shot, or 0 when
 * none is free. The w components of the side and up axes are cleared twice.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

struct Moby;

typedef struct BladeSlingerShotState {
    struct Moby *owner;         /* 0x00 */
    char pad_04[4];
    VEC3 direction;             /* 0x08 */
} BladeSlingerShotState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    BladeSlingerShotState *state; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetPosition(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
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

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

Moby *BladeSlingerShot_Spawn__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *pos, const VEC3 *direction)
{
    MATRIX4 matrix;
    Moby *moby;

    Copy4(&matrix.forward, direction);
    BuildBasis(&matrix, &G_UpVector);
    Copy4(&matrix.pos, pos);
    SetAffine(&matrix);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xC8E9A817, 0xC8E9A817, &matrix, 0);
    if (moby != 0) {
        BladeSlingerShotState *state = moby->state;

        state->owner = owner;
        Copy(&state->direction, direction);
    }
    return moby;
}
