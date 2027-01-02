/* PirateCannonShot_Fire__FPC4VEC3T0P4Moby -- 572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fires a cannon ball from one point at another: gives it the speed along the ground and the upward speed that make it land there.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct MobyType MobyType;
typedef struct Moby Moby;

typedef struct CannonShotState {
    char pad_00[8];
    Moby *owner;                    /* 0x08 */
    VEC3 velocity;                  /* 0x0C */
} CannonShotState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CannonShotState *state;         /* 0x58 */
};

extern MobyType *D_L23_0020C754;

extern float sqrtf(float x);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);

/* Copies the turn of a matrix and moves it to a point. */
static __inline__ void CopyMatrixAt(MATRIX4 *out, const MATRIX4 *in, const VEC3 *pos)
{
    float m20 = in->row[2].x, m21 = in->row[2].y, m22 = in->row[2].z, m23 = in->row[2].w;
    float m00 = in->row[0].x, m01 = in->row[0].y, m02 = in->row[0].z, m03 = in->row[0].w;
    float m10 = in->row[1].x, m11 = in->row[1].y, m12 = in->row[1].z, m13 = in->row[1].w;
    float m33 = in->row[3].w;
    float x = pos->x, y = pos->y, z = pos->z;

    out->row[2].x = m20;
    out->row[2].y = m21;
    out->row[2].z = m22;
    out->row[2].w = m23;
    out->row[0].x = m00;
    out->row[0].y = m01;
    out->row[0].z = m02;
    out->row[0].w = m03;
    out->row[1].x = m10;
    out->row[1].y = m11;
    out->row[1].z = m12;
    out->row[1].w = m13;
    out->row[3].w = m33;
    out->row[3].x = x;
    out->row[3].y = y;
    out->row[3].z = z;
}

/* Makes the vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC2 *v)
{
    float scale = v->x * v->x + v->y * v->y;
    float one = 1.0f;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

/* The upward speed that brings something in this time from one height to one unit above another. */
static __inline__ float GetLaunchSpeed(float from, float to, float time)
{
    float height = from + time * time * -4.9f - (to + 1.0f);
    float back = -time;

    return height / back;
}

void PirateCannonShot_Fire__FPC4VEC3T0P4Moby(const VEC3 *start, const VEC3 *target, Moby *owner)
{
    MATRIX4 matrix;
    Moby *shot;

    CopyMatrixAt(&matrix, &owner->matrix, start);
    shot = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L23_0020C754, 0x972BED7D, &matrix, 0xFF, 0);
    if (shot != 0) {
        CannonShotState *state = shot->state;
        VEC2 dir;
        float distance, speed, time;

        state->owner = owner;
        dir.x = target->x - start->x;
        dir.y = target->z - start->z;
        distance = Normalize(&dir);
        speed = MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (20.0f * (1.0f / 25.0f));
        state->velocity.x = speed * dir.x;
        state->velocity.z = speed * dir.y;
        time = distance / (MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 20.0f);
        state->velocity.y = GetLaunchSpeed(start->y, target->y, time) * (1.0f / 25.0f);
    }
}
