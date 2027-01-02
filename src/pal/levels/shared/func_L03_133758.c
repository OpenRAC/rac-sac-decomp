/* func_L03_133758 -- 648 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a timed hop when there is ground within reach of the predicted landing
 * point: stores the launch speed, the play rate and the mode, and returns 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1CEFE0.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Hit {
    char pad_00[0xC];
    unsigned char flags_0C;
    char pad_0D[0x13];
} Hit;

typedef struct Object {
    char pad_00[0x20];
    Vec3 velocity_20;
    float pad_2C;
    Vec3 position_30;
} Object;

typedef struct Config {
    char pad_00[0x30];
    float height_30;
    float time_34;
} Config;

typedef struct State {
    char pad_00[0x34];
    float rate_34;
    char pad_38[4];
    float speed_3C;
    int mode_40;
} State;

extern float sqrtf(float x);
extern float D_L03_00302A44;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, Hit *hit, Vec3 *position, float drop, int mask, int flags);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void SolveFall(float speed, float height, float *first, float *second)
{
    float b = -speed;
    float disc = b * b - height * (20.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
    float root;

    *second = 0.0f;
    *first = *second;
    if (disc < 0.0f)
        return;
    root = sqrtf(disc);
    *second = (speed + root) * (1.0f / (10.0f * (1.0f / 25.0f) * (1.0f / 25.0f)));
    *first = (speed - root) * (1.0f / (10.0f * (1.0f / 25.0f) * (1.0f / 25.0f)));
}

static __inline__ int IsFlagClear(const Hit *hit)
{
    return !(hit->flags_0C & 1);
}

int func_L03_133758(State *state, Object *object, Vec3 *delta, Config *config)
{
    Vec3 point;
    Hit hit;
    float distance;
    float gap;
    float speed;
    float first;
    float second;
    float rate0;
    float rate1;

    if (config->time_34 <= 0.00001f)
        return 0;
    Add(&point, &object->position_30, delta);
    AddScaled(&point, &point, &object->velocity_20, config->time_34);
    point.y += config->height_30;
    if ((MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &hit, &point, point.y - D_L03_00302A44, 0x838, 0) & 0xFF) && IsFlagClear(&hit)
        && distance <= config->height_30 + config->height_30) {
        gap = config->height_30 - distance;
        speed = sqrtf((config->height_30 + config->height_30) * (10.0f * (1.0f / 25.0f) * (1.0f / 25.0f)));
        state->speed_3C = speed;
        SolveFall(speed, gap, &first, &second);
        if (second > 0.0f && first > 0.0f) {
            rate1 = config->time_34 / second;
            rate0 = config->time_34 / first;
            if (__builtin_fabsf(state->rate_34 - rate1) < __builtin_fabsf(state->rate_34 - rate0))
                state->rate_34 = rate1;
            else
                state->rate_34 = rate0;
        } else if (second > 0.0f) {
            state->rate_34 = config->time_34 / second;
        } else {
            state->rate_34 = config->time_34 / first;
        }
        state->mode_40 = 4;
        return 1;
    }
    return 0;
}
