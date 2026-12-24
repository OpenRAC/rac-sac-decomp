/* DeathSparkles_Start__FPC4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams -- 3328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills every bone segment of a dying character with pairs of sparkles, as
 * many as its length and the density ask for, and lets some of them send two
 * ghost particles upwards. The game squares the shortest length once more
 * before it compares it with the squared distance, and it sets the w of the
 * sparkle position and of the ghost velocity although nothing reads them.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_073190.c.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    MATRIX4 matrix;
} Moby;

typedef struct {
    float size_min;
    float size_max;
    float angle;
    int spin_min;
    int spin_max;
    int life_min;
    int life_max;
    float fade;
    unsigned int color_a;
    unsigned int color_b;
    float density;
    float drag;
} DeathSparklesParams;

typedef struct {
    unsigned int color_a;
    unsigned int color_b;
    float chance;
    float speed;
    int life_min;
    int life_max;
    int spin_min;
    int spin_max;
    float size_min;
    float size_max;
    float end_min;
    float end_max;
    float angle;
} DeathSparklesGhostParams;

typedef struct {
    VEC3 pos;
    VEC3 velocity;
    float size;
    float drag;
    float life;
    float fade;
    float rate;
    float turn_cos;
    float turn_sin;
    float spin_sin;
    float spin_cos;
    float grow;
    unsigned int color;
    float weight;
    float spin;
    int alpha;
} Particle;

extern const VEC3 G_ZeroVector;
extern const VEC3 G_UpVector;
extern int D_L03_00296D64;
extern int D_L03_00296D68;
extern int D_L03_00296D6C;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern unsigned int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int enabled);
extern MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int adjust);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomFloat(void)
{
    return rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static inline int RandomBelow(int range)
{
    if (range)
        return rand() % range;
    return 0;
}

static inline int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static inline const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Square(float x)
{
    return x * x;
}

static inline float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static inline void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(VEC3 *d, const VEC3 *v, float k)
{
    d->x = k * v->x;
    d->y = k * v->y;
    d->z = k * v->z;
}

static inline void Sub(VEC3 *d, const VEC3 *a, const VEC3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void AddScaled(VEC3 *d, const VEC3 *a, const VEC3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void SinCos(float angle, float *s, float *c)
{
    float cosine = cosf(angle);
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    *s = sine;
    *c = cosine;
}

static inline void Start(Particle *p, const VEC3 *pos, const VEC3 *velocity, float size, float drag, float life,
                         float fade, float angle, float grow, unsigned int color, float weight, float spin)
{
    Copy(&p->pos, pos);
    Copy(&p->velocity, velocity);
    p->size = size;
    p->drag = drag;
    p->life = life;
    p->fade = fade;
    p->grow = grow;
    p->color = color;
    p->weight = weight;
    p->spin = spin;
    p->alpha = 1000;
    p->rate = (float)(p->color >> 24) / p->fade;
    SinCos(RandomRange(-3.1415927410125732f, 3.1415927410125732f), &p->turn_sin, &p->turn_cos);
    SinCos(angle, &p->spin_sin, &p->spin_cos);
}

void DeathSparkles_Start__FPC4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(const Moby *moby, const DeathSparklesParams *trail, const DeathSparklesGhostParams *spark)
{
    VEC3 from;
    VEC3 to;
    VEC3 delta;
    VEC4 push;
    VEC4 pos;
    int got;
    int count;
    int extra;
    int one;
    float density = trail->density * Sqrt(Dot((VEC3 *)&moby->matrix.row[2], (VEC3 *)&moby->matrix.row[2]));
    float shortest = Square(1.0f / density);
    unsigned int bones;
    unsigned int i;

    bones = ANIM_GetBoneCount__FPC4Moby(moby);
    for (i = 1; i < bones; i++) {
        MATRIX4 *parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, i, 0);
        MATRIX4 *bone = ANIM_GetBoneMatrix__FPC4MobyUib(moby, i, 0);
        float distance;
        int threshold;
        Particle *first;
        Particle *second;
        Particle *end;
        int k;

        distance = DistanceSquared((VEC3 *)&parent->row[3], (VEC3 *)&bone->row[3]);
        if (distance < Square(shortest))
            continue;
        if (Dot((VEC3 *)&bone->row[2], (VEC3 *)&bone->row[2]) < 1e-05f)
            continue;
        Copy(&from, (VEC3 *)&parent->row[3]);
        Copy(&to, (VEC3 *)&bone->row[3]);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&from, &moby->matrix, &from);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&to, &moby->matrix, &to);
        Sub(&delta, &to, &from);
        threshold = 0;
        if (spark) {
            threshold = (unsigned int)(spark->chance * 2147483648.0f);
            Scale((VEC3 *)&push, &G_UpVector, spark->speed);
            push.w = 1.0f;
        }
        count = density * Sqrt(distance);
        if (count <= 0)
            continue;
        first = PAR_Emit__FPiii(&got, D_L03_00296D64, count);
        count = *MinRef(&count, &got);
        second = PAR_Emit__FPiii(&extra, D_L03_00296D68, count);
        end = second + extra;
        for (k = 0; k < count; k++) {
            float t = (float)k / (float)count;
            float life;
            float size;
            float fade;
            float angle;
            float spin;

            AddScaled((VEC3 *)&pos, &from, &delta, t);
            pos.w = 1.0f;
            life = RandomInt(trail->life_min, trail->life_max);
            size = RandomRange(trail->size_min, trail->size_max);
            fade = life * trail->fade;
            angle = RandomRange(-trail->angle, trail->angle);
            spin = RandomInt(trail->spin_min, trail->spin_max);
            if (second != end) {
                Start(second, (VEC3 *)&pos, &G_ZeroVector, size, trail->drag, life, fade, angle, 0.0f, trail->color_a, 0.0f, spin);
                second++;
            }
            Start(first, (VEC3 *)&pos, &G_ZeroVector, size * 0.6f, trail->drag, life, fade, -angle, 0.0f, trail->color_b, 0.0f, spin);
            first++;
            if (spark && rand() <= threshold) {
                Particle *p;
                float grow;

                life = RandomInt(spark->life_min, spark->life_max);
                size = RandomRange(spark->size_min, spark->size_max);
                grow = (RandomRange(spark->end_min, spark->end_max) - size) / life;
                spin = RandomInt(spark->spin_min, spark->spin_max);
                angle = RandomRange(-spark->angle, spark->angle);
                p = PAR_Emit__FPiii(&one, D_L03_00296D6C, 1);
                if (p) {
                    Start(p, (VEC3 *)&pos, (VEC3 *)&push, size, 0.0f, life, life, angle, grow, spark->color_a, 1.0f, spin);
                    p = PAR_Emit__FPiii(&one, D_L03_00296D6C, 1);
                    if (p)
                        Start(p, (VEC3 *)&pos, (VEC3 *)&push, size * 0.6f, 0.0f, life, life, -angle, grow * 0.6f, spark->color_b, 1.0f, spin);
                }
            }
        }
    }
}
