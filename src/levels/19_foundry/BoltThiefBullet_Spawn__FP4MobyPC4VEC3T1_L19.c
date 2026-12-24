/* BoltThiefBullet_Spawn__FP4MobyPC4VEC3T1 -- 836 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a bullet of the bolt thief at a place, pointing along a direction, and
 * gives it a random spin axis. Returns the bullet, or 0 when none is free.
 * The w of the right axis is set to 0 twice, as in the retail code.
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

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    struct BoltThiefBulletState *state; /* 0x58 */
} Moby;

typedef struct BoltThiefBulletState {
    Moby *owner;                    /* 0x00 */
    const void *definition;         /* 0x04 */
    VEC3 direction;                 /* 0x08 */
    VEC3 spinAxis;                  /* 0x14 */
} BoltThiefBulletState;

extern const VEC3 G_UpVector;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

/* Fills the other two axes of a matrix whose forward axis is set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, (const VEC4 *)up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float cosine;
    float sine;
    float ring;

    out->z = rand() * (1.0f / 1073741824.0f) - 1.0f;
    angle = rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

Moby *BoltThiefBullet_Spawn__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *pos, const VEC3 *direction)
{
    MATRIX4 matrix;
    Moby *bullet;

    Copy((VEC3 *)&matrix.forward, direction);
    BuildBasis(&matrix, &G_UpVector);
    Copy((VEC3 *)&matrix.pos, pos);
    SetAffine(&matrix);
    bullet = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x307D451B, 0x307D451B, &matrix, 0);
    if (bullet != 0) {
        BoltThiefBulletState *state = bullet->state;

        state->owner = owner;
        Copy(&state->direction, direction);
        RandomDirection(&state->spinAxis);
    }
    return bullet;
}
