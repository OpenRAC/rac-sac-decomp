/* SparkSpriteNew_Emit__FiPC4VEC3T1ffPC16SpriteEmitParams -- 1792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a random number of particles from a point, between the two counts of the settings,
 * in directions whose angle to a given axis lies between two angles. Each particle starts
 * at a random distance from the point along its direction and gets a random speed. Start
 * size, growth, lifetime, turn angle and color are drawn from ranges of the settings. The
 * record also gets the alpha decrease per time unit and the cosine and sine of a random
 * start angle and of the turn angle.
 *
 * Kept from the original: the fourth components of the position and of the direction are
 * set to 1, which nothing reads, and the difference of the two counts is tested for zero
 * after they were found to be different.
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

extern const Vec3 G_UpVector;
extern const Vec3 G_AtVector;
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
    if (lo == hi) {
        return lo;
    }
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

static __inline__ void CopyVec(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void ScaleTo(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-7f)) {
        float scale = 1.0f / sqrtf(square);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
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

void SparkSpriteNew_Emit__FiPC4VEC3T1ffPC16SpriteEmitParams(int emitter, const Vec3 *origin, const Vec3 *axis, float angle_min, float angle_max, const Settings *s)
{
    Vec3 side;
    Vec3 other;
    Vec4 pos;
    Vec4 dir;
    int count;
    Particle *p;
    int i;

    count = RandomInt(s->count_min_48, s->count_max_4C);
    p = PAR_Emit__FPiii(&count, emitter, count);
    if (count == 0) {
        return;
    }
    if (axis->y < 0.5f) {
        Cross(&side, &G_UpVector, axis);
    } else {
        Cross(&side, &G_AtVector, axis);
    }
    Normalize(&side);
    Cross(&other, axis, &side);
    for (i = 0; i < count; i++, p++) {
        float tilt;
        float heading;
        float sine;
        float cosine;
        float size;
        float growth;
        float life;
        float fade;
        float turn;
        float w_48;
        float angle;
        unsigned int color;

        pos.w = 1.0f;
        dir.w = 1.0f;
        tilt = RandomRange(angle_min, angle_max);
        ScaleTo((Vec3 *)&dir, axis, cosf(tilt));
        sine = sinf(tilt);
        heading = Random() * 6.2831855f;
        AddScaled((Vec3 *)&dir, (Vec3 *)&dir, &side, sine * cosf(heading));
        AddScaled((Vec3 *)&dir, (Vec3 *)&dir, &other, sine * sinf(heading));
        AddScaled((Vec3 *)&pos, origin, (Vec3 *)&dir, RandomUpTo(s->radius_08));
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
