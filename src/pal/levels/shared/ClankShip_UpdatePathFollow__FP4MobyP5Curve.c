/* ClankShip_UpdatePathFollow__FP4MobyP5Curve -- 504 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the ship along its path with rising speed and turns it towards the
 * path; returns 1 at once when the end was reached before. The normalised
 * direction of travel is worked out in a local vector and never used, and the
 * result of the turn is not used either.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Curve;
struct SpringParams;

typedef struct Curve {
    char pad_00[0x14];
    unsigned short count;       /* 0x14 */
} Curve;

typedef struct ShipState {
    char pad_00[0x10];
    VEC3 target;                /* 0x10 */
    char pad_1C[0x4];
    unsigned char segment;      /* 0x20 */
    unsigned char finished;     /* 0x21 */
    char pad_22[0x2];
    float turnSpeed;            /* 0x24 */
    float turnAngle;            /* 0x28 */
    float speed;                /* 0x2C */
} ShipState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    ShipState *state;           /* 0x58 */
} Moby;

extern const struct SpringParams D_L04_002CC078;

extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC3 *pos, VEC3 *target, const Curve *curve, unsigned char *segment, float speed, float distance, int a, VEC3 *b, float *c, int d);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle, const VEC3 *target, const struct SpringParams *spring);
extern float sqrtf(float x);

/* Scales a vector to length one; a vector near zero becomes the fallback. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
        return;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

int ClankShip_UpdatePathFollow__FP4MobyP5Curve(Moby *moby, Curve *curve)
{
    ShipState *state = moby->state;
    VEC3 oldPos;
    VEC3 direction;
    int result;

    if (state->finished) {
        return 1;
    }
    CopyVec(&oldPos, &moby->pos);
    result = GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->pos, &state->target, curve, &state->segment, state->speed, 1.2f, 1, 0, 0, 1);
    state->finished = state->segment == curve->count - 2;
    state->speed += 4.5f * (1.0f / 25.0f) * (1.0f / 25.0f);
    Subtract(&direction, &moby->pos, &oldPos);
    if (state->finished) {
        direction.y = 0.0f;
    }
    NormalizeOr(&direction, &moby->forward);
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &state->turnSpeed, &state->turnAngle, &state->target, &D_L04_002CC078);
    return result;
}
