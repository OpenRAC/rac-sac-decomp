/* SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff -- 1324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a random number of particles around a point, between the two counts of
 * the settings. Each particle starts at a random place in a flat disk and
 * flies in a direction whose angle to the up axis lies between the two given
 * angles, with a random speed. Start size, growth, lifetime, turn angle and
 * color are drawn from ranges of the settings. The record also gets the alpha
 * decrease per time unit and the cosine and sine of a random start angle and
 * of the turn angle. The fourth components of the position and the direction
 * are set to 1 but never read, as in the original.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_10A370.c.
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
    float w_00;
    float w_04;
    float radius_08;
    float speed_min_0C;
    float speed_max_10;
    float size_min_14;
    float size_max_18;
    float end_size_min_1C;
    float end_size_max_20;
    float turn_min_24;
    float turn_max_28;
    float w_min_2C;
    float w_max_30;
    float life_min_34;
    float life_max_38;
    float fade_3C;
    int color_a_40;
    int color_b_44;
    int count_min_48;
    int count_max_4C;
} Settings;

typedef struct {
    Vec3 pos_00;
    Vec3 vel_0C;
    float size_18;
    float w_1C;
    float life_20;
    float fade_24;
    float fade_step_28;
    float angle_cos_2C;
    float angle_sin_30;
    float turn_sin_34;
    float turn_cos_38;
    float growth_3C;
    unsigned int color_40;
    float w_44;
    float w_48;
    int state_4C;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Particle *PAR_Emit__FPiii(int *granted, int emitter, int count);
extern unsigned int MU_LerpColor__FUiUif(int a, int b, float t);

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomInt(int lo, int hi)
{
    return lo + RandomBelow(hi - lo);
}

static __inline__ float Random(void)
{
    return rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * Random();
}

static __inline__ float RandomUpTo(float limit)
{
    return limit * Random();
}

static __inline__ void CopyVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float square = 1.0f - cosine * cosine;
    float sine = sqrtf(square);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void InitParticle(Particle *p, Vec3 *pos, Vec3 *vel, float size, float w_1C, float life, float fade, float growth, float w_44, float w_48, unsigned int color)
{
    CopyVec(&p->pos_00, pos);
    CopyVec(&p->vel_0C, vel);
    p->size_18 = size;
    p->w_1C = w_1C;
    p->life_20 = life;
    p->fade_24 = fade;
    p->growth_3C = growth;
    p->w_44 = w_44;
    p->w_48 = w_48;
    p->color_40 = color;
    p->state_4C = 0;
    p->fade_step_28 = (color >> 24) / p->fade_24;
}

void SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(int emitter, Vec3 *origin, Settings *s, float angle_min, float angle_max)
{
    Vec4 pos;
    Vec4 dir;
    int count;
    Particle *p;
    int i;
    float tilt;
    float heading;
    float sine;
    float size;
    float growth;
    float life;
    float fade;
    float turn;
    float w_48;
    float angle;
    float cosine;
    unsigned int color;

    pos.w = 1.0f;
    dir.w = 1.0f;
    count = RandomInt(s->count_min_48, s->count_max_4C);
    p = PAR_Emit__FPiii(&count, emitter, count);
    for (i = 0; i < count; i++, p++) {
        tilt = RandomRange(angle_min, angle_max);
        heading = Random() * 2.0f * 3.1415927f;
        dir.x = cosf(heading);
        dir.z = sinf(heading);
        CopyVec((Vec3 *)&pos, origin);
        dir.y = 0.0f;
        AddScaled((Vec3 *)&pos, (Vec3 *)&dir, RandomUpTo(s->radius_08));
        sine = sinf(tilt);
        dir.x *= sine;
        dir.z *= sine;
        dir.y = cosf(tilt);
        Scale((Vec3 *)&dir, RandomRange(s->speed_min_0C, s->speed_max_10));
        size = RandomRange(s->size_min_14, s->size_max_18);
        growth = RandomRange(s->end_size_min_1C, s->end_size_max_20);
        life = RandomRange(s->life_min_34, s->life_max_38);
        growth = (growth - size) / life;
        fade = s->fade_3C * life;
        turn = RandomRange(s->turn_min_24, s->turn_max_28);
        color = MU_LerpColor__FUiUif(s->color_a_40, s->color_b_44, Random());
        w_48 = RandomRange(s->w_min_2C, s->w_max_30);
        InitParticle(p, (Vec3 *)&pos, (Vec3 *)&dir, size, s->w_00, life, fade, growth, s->w_04, w_48, color);
        angle = RandomRange(-3.1415927f, 3.1415927f);
        cosine = cosf(angle);
        sine = SineFromCosine(angle, cosine);
        p->angle_cos_2C = cosine;
        p->angle_sin_30 = sine;
        cosine = cosf(turn);
        sine = SineFromCosine(turn, cosine);
        p->turn_sin_34 = sine;
        p->turn_cos_38 = cosine;
    }
}
