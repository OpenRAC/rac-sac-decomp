/* func_L03_148DE8 -- 868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a new particle its random start values from the settings of its emitter: color, a velocity inside a cone,
 * angle, texture seed, size, delay and alpha, with the two rates at which the alpha grows and fades.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0E8D48.c.
 */
typedef struct {
    float x;
    float y;
} VEC2;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float low;
    float high;
} Range;

typedef struct {
    int low;
    int high;
} IntRange;

typedef struct {
    Range speed;                /* 0x00 */
    Range angle;                /* 0x08 */
    Range size;                 /* 0x10 */
    IntRange delay;             /* 0x18 */
    IntRange time;              /* 0x20 */
    float cone;                 /* 0x28 */
    int unk_2C;
    unsigned int colorLow;      /* 0x30 */
    unsigned int colorHigh;     /* 0x34 */
} Settings;

typedef struct {
    char pad_00[0x0C];
    VEC3 velocity;              /* 0x0C */
    VEC3 localVelocity;         /* 0x18 */
    float angle;                /* 0x24 */
    Settings *settings;         /* 0x28 */
    void *matrix;               /* 0x2C */
    unsigned int color;         /* 0x30 */
    int age;                    /* 0x34 */
    int delay;                  /* 0x38 */
    float growRate;             /* 0x3C */
    float fadeRate;             /* 0x40 */
    int unk_44;
    float alpha;                /* 0x48 */
    unsigned char seed;         /* 0x4C */
    unsigned char size;         /* 0x4D */
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *v);

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ int RandomInt(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomIntRange(int low, int high)
{
    return low + RandomInt(high - low);
}

static __inline__ int IsZero(float value)
{
    return __builtin_fabsf(value) <= 1e-5f;
}

static __inline__ void Direction(VEC2 *v, float angle)
{
    v->x = cosf(angle);
    v->y = sinf(angle);
}

static __inline__ void ScaleXZ(VEC3 *out, const VEC2 *direction, float scale)
{
    out->x = scale * direction->x;
    out->z = scale * direction->y;
}

static __inline__ void SetConeVelocity(Particle *particle, float cone, float speed)
{
    unsigned char zero = IsZero(cone);

    if (zero) {
        particle->localVelocity.x = 0.0f;
        particle->localVelocity.y = speed;
        particle->localVelocity.z = 0.0f;
    } else {
        VEC2 side;
        float tilt = cone * Random();

        Direction(&side, Random() * 2.0f * 3.1415927f);
        particle->localVelocity.y = cosf(tilt) * speed;
        ScaleXZ(&particle->localVelocity, &side, sinf(tilt) * speed);
    }
}

void func_L03_148DE8(Particle *particle)
{
    Settings *settings = particle->settings;

    particle->color = MU_LerpColor__FUiUif(settings->colorLow, settings->colorHigh, Random());
    SetConeVelocity(particle, settings->cone, RandomRange(settings->speed.low, settings->speed.high));
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&particle->velocity, particle->matrix, &particle->localVelocity);
    particle->angle = RandomRange(settings->angle.low, settings->angle.high);
    particle->seed = RandomInt(256);
    particle->size = (int)(RandomRange(settings->size.low, settings->size.high) * 256.0f);
    if (particle->size == 0) {
        particle->size = 1;
    }
    particle->delay = RandomIntRange(settings->delay.low, settings->delay.high);
    particle->age = 0;
    particle->alpha = RandomInt(47) + 80;
    particle->unk_44 = 0;
    particle->growRate = particle->alpha / RandomIntRange(settings->time.low, settings->time.high);
    particle->fadeRate = -particle->alpha / RandomIntRange(settings->time.low, settings->time.high);
}
