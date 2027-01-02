/* Lvl01TankShot_Fire__FP4MobyPC4VEC3T1 -- 732 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a tank shot at the given muzzle position and works out the velocity that
 * carries it in an arc to the floor under the target; returns the new shot.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Reticle {
    char pad_00[0x48];
} Reticle;

typedef struct TankShotState {
    struct Moby *owner;     /* 0x00 */
    char pad_04[0x4];
    VEC3 velocity;          /* 0x08 */
    VEC3 target;            /* 0x14 */
    VEC3 floorNormal;       /* 0x20 */
    float time;             /* 0x2C */
    Reticle reticle;        /* 0x30 */
} TankShotState;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x18];
    TankShotState *state;   /* 0x58 */
    char pad_5C[0x14];
    float timer;            /* 0x70 */
} Moby;

struct MobyType;
struct ReticleParams;

extern const struct MobyType *D_L01_0026C4D4;
extern const struct ReticleParams g_reticleDefaultParams;
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern float GU_FindFloorHeightBelowHero__FP4VEC3(VEC3 *normal);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *reticle, int type, unsigned int a, unsigned int b, const struct ReticleParams *params);

/* Copies the orientation of a matrix and the last element of its position. */
static __inline__ void CopyRotation(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.w = in->pos.w;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Gives the horizontal part of a vector a new length and returns the former one. */
static __inline__ float SetHorizontalLength(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z; /* the squared length at first */
    float len;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    len = sqrtf(scale);
    scale = length / len;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return len;
}

Moby *Lvl01TankShot_Fire__FP4MobyPC4VEC3T1(Moby *self, const VEC3 *muzzle, const VEC3 *target)
{
    MATRIX4 matrix;
    Moby *shot;

    CopyRotation(&matrix, &self->matrix);
    matrix.pos.x = muzzle->x;
    matrix.pos.y = muzzle->y;
    matrix.pos.z = muzzle->z;
    shot = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L01_0026C4D4, 0xE3597719, &matrix, 0xFF, 0);
    if (shot != 0) {
        TankShotState *state = shot->state;
        VEC3 *velocity = &state->velocity;
        const VEC3 *start = (const VEC3 *)&matrix.pos;
        VEC3 floorTarget;
        VEC3 delta;
        float floorHeight;
        float distance;
        float coefficient;
        float speed;
        float minTime;
        float maxTime;
        float time;

        state->owner = self;
        floorHeight = GU_FindFloorHeightBelowHero__FP4VEC3(&state->floorNormal);
        floorTarget.x = target->x;
        floorTarget.z = target->z;
        floorTarget.y = floorHeight;
        Subtract(&delta, &floorTarget, start);
        distance = SetHorizontalLength(&delta, 1.0f);
        coefficient = MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
        speed = coefficient * (10.0f * (1.0f / 25.0f));
        minTime = 2.0f / coefficient;
        maxTime = 50.0f / coefficient;
        time = distance / speed;
        if (time < minTime) {
            time = minTime;
            speed = distance / time;
        } else if (time > maxTime) {
            time = maxTime;
            speed = distance / time;
        }
        velocity->x = speed * delta.x;
        velocity->z = speed * delta.z;
        velocity->y = delta.y / time + time * ((1.0f / 25.0f) * (1.0f / 25.0f));
        state->target.x = floorTarget.x;
        state->target.z = floorTarget.z;
        state->target.y = floorHeight;
        state->time = time;
        shot->timer = 0.0f;
        Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticle, 1, 0x19, 0x1A, &g_reticleDefaultParams);
    }
    return shot;
}
