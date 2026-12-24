/* SparkSpriteNew_Explosion__FiPC4VEC3PC16SpriteEmitParams -- 1384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a burst of particles around a point. The number is random between the
 * two counts of the burst. Each particle gets a random direction on the unit
 * sphere, starts at a random distance up to the radius and moves outward with
 * a random speed; start size, end size, life, spin and wobble come from their
 * ranges, the size change per frame is the size difference over the life, the
 * color is mixed at random between two colors and its alpha fades over a
 * fraction of the life. A random start angle and the spin are stored as cosine
 * and sine. As in the original, the fourth components of the position and the
 * velocity are set to 1 but never read, and the difference of the two counts
 * is tested for zero again after they were found to be different.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_109E18.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float drag_00;
    float gravity_04;
    float radius_08;
    float speed_min_0C;
    float speed_max_10;
    float start_min_14;
    float start_max_18;
    float end_min_1C;
    float end_max_20;
    float spin_min_24;
    float spin_max_28;
    float wobble_min_2C;
    float wobble_max_30;
    float life_min_34;
    float life_max_38;
    float fade_3C;
    unsigned int color_min_40;
    unsigned int color_max_44;
    int count_min_48;
    int count_max_4C;
} Burst;

typedef struct {
    Vec3 position_00;
    Vec3 velocity_0C;
    float size_18;
    float drag_1C;
    float life_20;
    float fade_time_24;
    float fade_rate_28;
    float turn_cosine_2C;
    float turn_sine_30;
    float spin_sine_34;
    float spin_cosine_38;
    float growth_3C;
    unsigned int color_40;
    float gravity_44;
    float wobble_48;
    int field_4C;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *PAR_Emit__FPiii(int *count, int emitter, int requested);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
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

static __inline__ void RandomDirection(Vec4 *out)
{
    float angle;
    float cosine;
    float sine;
    float planar;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = SineFromCosine(angle, cosine);
    planar = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * planar;
    out->y = sine * planar;
}

static __inline__ void AddScaled(Vec4 *out, const Vec3 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Scale(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Copy(Vec3 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

void SparkSpriteNew_Explosion__FiPC4VEC3PC16SpriteEmitParams(int emitter, const Vec3 *center, const Burst *burst)
{
    int count = RandomInt(burst->count_min_48, burst->count_max_4C);
    Particle *particles;
    Particle *particle;
    int i;

    particles = PAR_Emit__FPiii(&count, emitter, count);
    for (i = 0, particle = particles; i < count; i++, particle++) {
        Vec4 position;
        Vec4 velocity;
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
        unsigned int color;

        position.w = 1.0f;
        velocity.w = 1.0f;
        RandomDirection(&velocity);
        AddScaled(&position, center, &velocity, RandomBelow(burst->radius_08));
        Scale(&velocity, RandomFloat(burst->speed_min_0C, burst->speed_max_10));
        start = RandomFloat(burst->start_min_14, burst->start_max_18);
        end = RandomFloat(burst->end_min_1C, burst->end_max_20);
        life = RandomFloat(burst->life_min_34, burst->life_max_38);
        growth = (end - start) / life;
        fade = burst->fade_3C * life;
        spin = RandomFloat(burst->spin_min_24, burst->spin_max_28);
        color = MU_LerpColor__FUiUif(burst->color_min_40, burst->color_max_44, RandomUnit());
        wobble = RandomFloat(burst->wobble_min_2C, burst->wobble_max_30);
        drag = burst->drag_00;
        gravity = burst->gravity_04;
        Copy(&particle->position_00, &position);
        Copy(&particle->velocity_0C, &velocity);
        particle->size_18 = start;
        particle->drag_1C = drag;
        particle->life_20 = life;
        particle->fade_time_24 = fade;
        particle->growth_3C = growth;
        particle->gravity_44 = gravity;
        particle->wobble_48 = wobble;
        particle->color_40 = color;
        particle->field_4C = 0;
        particle->fade_rate_28 = (float)(color >> 24) / particle->fade_time_24;
        turn = RandomFloat(-3.1415927410125732f, 3.1415927410125732f);
        cosine = cosf(turn);
        sine = SineFromCosine(turn, cosine);
        particle->turn_cosine_2C = cosine;
        particle->turn_sine_30 = sine;
        cosine = cosf(spin);
        sine = SineFromCosine(spin, cosine);
        particle->spin_sine_34 = sine;
        particle->spin_cosine_38 = cosine;
    }
}
