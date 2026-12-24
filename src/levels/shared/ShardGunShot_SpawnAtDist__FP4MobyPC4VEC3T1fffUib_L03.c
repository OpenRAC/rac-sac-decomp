/* ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a shard gun shot a given distance along its direction, fills in its owner,
 * speed and damage, gives it a random thickness and starts its ribbon trail.
 *
 * As in the original code, the w of the right and up rows is set to zero twice.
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

typedef struct ShotState {
    struct Moby *owner; /* 0x00 */
    char pad_04[0x4];
    float speed; /* 0x08 */
    float distance; /* 0x0C */
    unsigned int damage; /* 0x10 */
    unsigned char unk_14; /* 0x14 */
    char pad_15[0x3];
    char ribbon[0x4]; /* 0x18 */
} ShotState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    ShotState *state; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern void ShardGunShot_EmitRibbonJoint__FP20RIBBON_Linear2DGroupPC4VEC3T1(void *group, const VEC3 *pos, const VEC3 *direction);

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

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *forward, const VEC3 *up)
{
    m->forward.x = forward->x;
    m->forward.y = forward->y;
    m->forward.z = forward->z;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *a, const VEC3 *b, float s)
{
    float x = a->x + b->x * s;
    float y = a->y + b->y * s;
    float z = a->z + b->z * s;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void Scale(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* A random value from min to min + range. */
static __inline__ float RandomRange(float min, float range)
{
    return rand() * 4.65661287e-10f * range + min;
}

Moby *ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib(Moby *owner, const VEC3 *pos, const VEC3 *direction, float speed, float distance, float size, unsigned int damage, int unk_14)
{
    MATRIX4 matrix;
    Moby *moby;

    BuildBasis(&matrix, direction, &G_UpVector);
    AddScaled(&matrix.pos, pos, direction, distance);
    SetAffine(&matrix);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x5A4AF1C8, 0x5A4AF1C8, &matrix, 0);
    if (moby != 0) {
        ShotState *state = moby->state;
        float scale;

        state->distance = distance;
        state->owner = owner;
        state->damage = damage;
        state->speed = speed;
        state->unk_14 = unk_14;
        scale = RandomRange(0.349999994f, 1.64999998f);
        if (size > 1.0f) {
            scale = 4.0f;
        }
        Scale(&moby->matrix.up, scale);
        Scale(&moby->matrix.right, scale);
        ShardGunShot_EmitRibbonJoint__FP20RIBBON_Linear2DGroupPC4VEC3T1(state->ribbon, pos, (const VEC3 *)&moby->matrix.forward);
        ShardGunShot_EmitRibbonJoint__FP20RIBBON_Linear2DGroupPC4VEC3T1(state->ribbon, (const VEC3 *)&moby->matrix.pos, (const VEC3 *)&moby->matrix.forward);
    }
    return moby;
}
