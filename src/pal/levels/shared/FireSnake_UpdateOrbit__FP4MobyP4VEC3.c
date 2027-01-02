/* FireSnake_UpdateOrbit__FP4MobyP4VEC3 -- 1020 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the fire snake on its circle around its owner and returns the new position. The snake
 * looks for the next enemy ahead on the circle, and its distance from the owner follows the
 * distance of that enemy. As in the retail code, the target of the turn rate is set again to the
 * same value for every nearer enemy, and the number of enemies is tested twice.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    struct FireSnakeState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct FireSnakeState {
    Moby *owner;                    /* 0x000 */
    char pad_004[0x2A8];
    VEC2 direction;                 /* 0x2AC */
    float turnRate;                 /* 0x2B4 */
    float turnVelocity;             /* 0x2B8 */
    float distance;                 /* 0x2BC */
    float distanceVelocity;         /* 0x2C0 */
} FireSnakeState;

extern float cosf(float x);
extern float sqrtf(float x);
extern float acosf(float x);

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **results, int max, const VEC3 *center, float radius, int flags, int a, int b, int c);

extern int GU_IsPointToLeft__H2Z4VEC2Z4VEC2_PCX01PCX11_b(const VEC2 *direction, const VEC2 *point);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    return angle < 0.0f ? -sine : sine;
}

static __inline__ void Turn(FireSnakeState *state, float cosine, float sine)
{
    float x = state->direction.x;
    float y = state->direction.y;

    state->direction.x = cosine * x - sine * y;
    state->direction.y = cosine * y + sine * x;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Adds a vector of the ground plane. */
static __inline__ void AddScaled(VEC3 *out, const VEC2 *direction, float scale)
{
    out->x += direction->x * scale;
    out->z += direction->y * scale;
}

static __inline__ float Dot(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1];
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float ClampTo(const float *value, float low, float high)
{
    return *Clamp(value, &low, &high);
}

static __inline__ float ClampValue(float value, float low, float high)
{
    return *Clamp(&value, &low, &high);
}

/* Normalizes the vector and returns the length it had, or takes the fallback when it is too short. */
static __inline__ float NormalizeOr(VEC2 *v, const VEC2 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y;
    float length;
    float scale;

    if (lengthSquared < 1.0f / 1048576.0f) {
        v->x = fallback->x;
        v->y = fallback->y;
        return 0.0f;
    }
    length = Sqrt(lengthSquared);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

/* Moves a value to its target like a damped spring. */
static __inline__ void Spring(float *value, float *speed, float target)
{
    float distance = *value - target;
    float change = (*speed + distance * (3.0f * (1.0f / 25.0f))) * 0.90483743f;
    float next = change + distance * 0.90483743f;

    *speed = change - next * (3.0f * (1.0f / 25.0f));
    *value = next + target;
}

void FireSnake_UpdateOrbit__FP4MobyP4VEC3(Moby *moby, VEC3 *out)
{
    Moby *mobys[16];
    FireSnakeState *state = moby->state;
    Moby *owner = state->owner;
    const VEC3 *center = &owner->pos;
    float angle = state->turnRate;
    float cosine = cosf(angle);
    float targetDistance;
    float targetRate;
    int count;

    Turn(state, cosine, SineFromCosine(angle, cosine));
    Copy(out, center);
    AddScaled(out, &state->direction, state->distance);
    out->y += 0.6f;
    targetDistance = 2.0f;
    targetRate = 6.2831855f * (1.0f / 25.0f);
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        mobys, 16, center, 6.0f, 0x69, 1, 2, 1);
    if (count > 0) {
        float best = 18.8495560f;
        int i;

        for (i = 0; i < count; i++) {
            Moby *enemy = mobys[i];

            if (!(enemy->flags & 8)) {
                VEC2 toEnemy;
                float distance;
                float length;
                float ahead;

                toEnemy.x = enemy->pos.x - center->x;
                toEnemy.y = enemy->pos.z - center->z;
                length = NormalizeOr(&toEnemy, &state->direction);
                distance = length;
                ahead = acosf(ClampValue(Dot(&toEnemy.x, &state->direction.x), -1.0f, 1.0f));
                if (GU_IsPointToLeft__H2Z4VEC2Z4VEC2_PCX01PCX11_b(&state->direction, &toEnemy))
                    ahead = 6.2831855f - ahead;
                if (ahead < best) {
                    best = ahead;
                    targetRate = 6.2831855f * (1.0f / 25.0f);
                    targetDistance = ClampTo(&distance, 2.0f, 6.0f);
                }
            }
        }
    }
    Spring(&state->distance, &state->distanceVelocity, targetDistance);
    Spring(&state->turnRate, &state->turnVelocity, targetRate);
}
