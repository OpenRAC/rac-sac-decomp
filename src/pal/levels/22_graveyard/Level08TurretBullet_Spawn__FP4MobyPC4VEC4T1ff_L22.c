/* Level08TurretBullet_Spawn__FP4MobyPC4VEC4T1ff -- 600 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a turret bullet at a position, facing along its direction, and sets its
 * speed, damage and owner. As in the retail code, the w of the forward axis is
 * first copied from the direction and then overwritten with zero.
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

struct Moby;

typedef struct TurretBulletState {
    struct Moby *owner;             /* 0x00 */
    float speed;                    /* 0x04 */
    VEC3 velocity;                  /* 0x08 */
    float damage;                   /* 0x14 */
    float time;                     /* 0x18 */
} TurretBulletState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    TurretBulletState *state;       /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char group);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Gives v unit length; a vector too short for that becomes the fallback. */
static __inline__ void NormalizeOr(VEC4 *v, const VEC3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-7f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(square);

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC4 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

Moby *Level08TurretBullet_Spawn__FP4MobyPC4VEC4T1ff(Moby *owner, const VEC4 *pos, const VEC4 *dir, float speed, float damage)
{
    MATRIX4 matrix;
    Moby *moby;

    CopyVec4(&matrix.forward, dir);
    Cross(&matrix.right, &G_UpVector, (const VEC3 *)dir);
    NormalizeOr(&matrix.right, &G_LeftVector);
    Cross(&matrix.up, (const VEC3 *)&matrix.forward, (const VEC3 *)&matrix.right);
    CopyVec4(&matrix.pos, pos);
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x73079448, 0, &matrix, 0);
    if (moby != 0) {
        TurretBulletState *state = moby->state;

        state->owner = owner;
        state->speed = speed * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (1.0f / 25.0f);
        Scale(&state->velocity, state->speed, dir);
        state->damage = damage;
        state->time = 0.0f;
    }
    return moby;
}
