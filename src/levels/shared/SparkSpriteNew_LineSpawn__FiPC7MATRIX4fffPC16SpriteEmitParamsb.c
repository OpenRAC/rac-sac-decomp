/* SparkSpriteNew_LineSpawn__FiPC7MATRIX4fffPC16SpriteEmitParamsb -- 1680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a random number of spark sprites along the side axis of a matrix,
 * each inside a disc around that line, with random size, life, colour, spin
 * and direction. With the last argument set the sprites rise along the up
 * axis; the forward velocity is written first and then overwritten.
 * The retail code also stores a fourth component in the position and velocity
 * that is never read, and tests the range of the count for zero a second time.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_10A888.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 side;
    VEC4 up;
    VEC4 front;
    VEC4 position;
} MATRIX4;

typedef struct {
    float x;
    float y;
} VEC2;

typedef struct {
    float drag;  /* 0x00 */
    float gravity;  /* 0x04 */
    float radius;  /* 0x08 */
    float speed_min;  /* 0x0C */
    float speed_max;  /* 0x10 */
    float start_min;  /* 0x14 */
    float start_max;  /* 0x18 */
    float end_min;  /* 0x1C */
    float end_max;  /* 0x20 */
    float spin_min;  /* 0x24 */
    float spin_max;  /* 0x28 */
    float wobble_min;  /* 0x2C */
    float wobble_max;  /* 0x30 */
    float life_min;  /* 0x34 */
    float life_max;  /* 0x38 */
    float fade;  /* 0x3C */
    unsigned int color_min;  /* 0x40 */
    unsigned int color_max;  /* 0x44 */
    int count_min;  /* 0x48 */
    int count_max;  /* 0x4C */
} SpriteEmitParams;

typedef struct {
    VEC3 position;  /* 0x00 */
    VEC3 velocity;  /* 0x0C */
    float size;  /* 0x18 */
    float drag;  /* 0x1C */
    float life;  /* 0x20 */
    float fade_time;  /* 0x24 */
    float fade_rate;  /* 0x28 */
    float turn_cosine;  /* 0x2C */
    float turn_sine;  /* 0x30 */
    float spin_sine;  /* 0x34 */
    float spin_cosine;  /* 0x38 */
    float growth;  /* 0x3C */
    unsigned int color;  /* 0x40 */
    float gravity;  /* 0x44 */
    float wobble;  /* 0x48 */
    int unk_4C;  /* 0x4C */
} SparkParticle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.6566129e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ float RandomBelow(float limit)
{
    return limit * RandomUnit();
}

static __inline__ int RandomIndex(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ int RandomInt(int low, int high)
{
    if (low == high) {
        return low;
    }
    return low + RandomIndex(high - low);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Step(VEC4 *out, const VEC4 *a, float s)
{
    out->x += a->x * s;
    out->y += a->y * s;
    out->z += a->z * s;
}

static __inline__ void Scale(VEC4 *out, float s, const VEC4 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

void SparkSpriteNew_LineSpawn__FiPC7MATRIX4fffPC16SpriteEmitParamsb(int system, const MATRIX4 *matrix, float width, float angle_min, float angle_max, const SpriteEmitParams *params, int rising)
{
    int count = RandomInt(params->count_min, params->count_max);
    SparkParticle *particles;
    SparkParticle *particle;
    int i;

    particles = PAR_Emit__FPiii(&count, system, count);
    for (i = 0, particle = particles; i < count; i++, particle++) {
        VEC4 position;
        VEC4 velocity;
        VEC2 disc;
        float start;
        float end;
        float life;
        float growth;
        float fade;
        float spin;
        float wobble;
        float turn;
        float cosine;
        float sine;
        float drag;
        float gravity;
        float reach;
        float angle;
        unsigned int color;

        position.w = 1.0f;
        velocity.w = 1.0f;
        AddScaled(&position, &matrix->position, &matrix->side, RandomFloat(-width, width));
        start = RandomFloat(params->start_min, params->start_max);
        angle = RandomUnit() * 2.0f * 3.1415927f;
        disc.x = cosf(angle);
        disc.y = sinf(angle);
        reach = RandomBelow(params->radius);
        Step(&position, &matrix->up, start + disc.x * reach);
        Step(&position, &matrix->front, disc.y * reach);
        end = RandomFloat(params->end_min, params->end_max);
        life = RandomFloat(params->life_min, params->life_max);
        growth = (end - start) / life;
        if (rising) {
            Scale(&velocity, RandomFloat(params->speed_min, params->speed_max), &matrix->front);
            Scale(&velocity, growth, &matrix->up);
        } else {
            float speed = RandomFloat(params->speed_min, params->speed_max);
            float tilt = RandomFloat(angle_min, angle_max);

            Scale(&velocity, cosf(tilt) * speed, &matrix->front);
            Step(&velocity, &matrix->up, sinf(tilt) * speed);
        }
        fade = params->fade * life;
        spin = RandomFloat(params->spin_min, params->spin_max);
        color = MU_LerpColor__FUiUif(params->color_min, params->color_max, RandomUnit());
        wobble = RandomFloat(params->wobble_min, params->wobble_max);
        drag = params->drag;
        gravity = params->gravity;
        Copy(&particle->position, &position);
        Copy(&particle->velocity, &velocity);
        particle->size = start;
        particle->drag = drag;
        particle->life = life;
        particle->fade_time = fade;
        particle->growth = growth;
        particle->gravity = gravity;
        particle->wobble = wobble;
        particle->color = color;
        particle->unk_4C = 0;
        particle->fade_rate = (float)(color >> 24) / particle->fade_time;
        turn = RandomFloat(-3.1415927f, 3.1415927f);
        cosine = cosf(turn);
        sine = SineFromCosine(turn, cosine);
        particle->turn_cosine = cosine;
        particle->turn_sine = sine;
        cosine = cosf(spin);
        sine = SineFromCosine(spin, cosine);
        particle->spin_sine = sine;
        particle->spin_cosine = cosine;
    }
}
