/* DUST_EmitWaveInCircle__FiUiPC16DUST_WaveEmitterPC4VEC3f -- 944 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the requested number of particles around a point. Each one gets the
 * color and the alpha of the settings, age 0, a rate from a random life in
 * seconds at 50 frames, a random angle, and sizes and motion values drawn
 * from the ranges of the settings and the source. Its horizontal direction is
 * random, its speed and its upward velocity come from two more ranges, and it
 * starts at a random distance up to the given radius from the center. The
 * function asks for more particles until all are made or none is given. The
 * retail code clears the speed first and takes the height of the direction
 * from it; the speed is then overwritten before its next use.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_103E30.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float low;
    float high;
} Range;

typedef struct {
    Range size_00;
    Range width_08;
    Range life_10;
    Range speed_18;
    float drag_20;
    float spin_24;
    unsigned int color_28;
} Settings;

typedef struct {
    Range gravity_00;
    Range growth_08;
    Range fade_10;
    Range lift_18;
    Settings *settings_20;
} Source;

typedef struct {
    unsigned int color_00;
    Vec3 pos_04;
    Vec3 velocity_10;
    int age_1C;
    float rate_20;
    float angle_24;
    float size_28;
    float width_2C;
    float drag_30;
    float spin_34;
    float gravity_38;
    float growth_3C;
    int alpha_40;
    float fade_44;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern Particle *PAR_Emit__FPiii(int *count, int group, int request);

static __inline__ float RandomFloat(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static __inline__ float RandomAngle(void)
{
    return RandomFloat() * 2.0f * 3.1415927f;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

void DUST_EmitWaveInCircle__FiUiPC16DUST_WaveEmitterPC4VEC3f(int group, int count, float radius, Source *source, Vec3 *center)
{
    Settings *settings = source->settings_20;
    Vec3 direction;
    float speed = 0.0f;
    int emitted;

    direction.y = speed;
    while (count != 0) {
        Particle *first = PAR_Emit__FPiii(&emitted, group, count);
        Particle *end;
        Particle *p;

        if (emitted == 0)
            break;
        end = first + emitted;
        for (p = first; p != end; p++) {
            float angle;
            float distance;

            p->color_00 = settings->color_28;
            p->age_1C = 0;
            p->rate_20 = 1.0f / (RandomRange(settings->life_10.low, settings->life_10.high) * 50.0f);
            p->angle_24 = RandomRange(0.0f, 6.2831855f);
            p->size_28 = RandomRange(settings->size_00.low, settings->size_00.high);
            p->width_2C = RandomRange(settings->width_08.low, settings->width_08.high);
            p->spin_34 = RandomRange(0.0f, settings->spin_24);
            p->drag_30 = settings->drag_20;
            p->gravity_38 = RandomRange(source->gravity_00.low, source->gravity_00.high);
            p->growth_3C = RandomRange(source->growth_08.low, source->growth_08.high);
            p->alpha_40 = settings->color_28 >> 24;
            p->fade_44 = RandomRange(source->fade_10.low, source->fade_10.high);
            speed = RandomRange(settings->speed_18.low, settings->speed_18.high);
            angle = RandomAngle();
            direction.x = cosf(angle);
            direction.z = sinf(angle);
            p->velocity_10.x = speed * direction.x;
            p->velocity_10.z = speed * direction.z;
            p->velocity_10.y = RandomRange(source->lift_18.low, source->lift_18.high);
            distance = RandomRange(0.0f, radius);
            AddScaled(&p->pos_04, center, &direction, distance);
        }
        count -= emitted;
    }
}
