/* Spitfire_EmitSpinWhip__FiPC22Spitfire_EmitterConfigPC4VEC3T2P4VEC3f -- 1124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a fan of particles along a direction that is turned by one angle step
 * around the axis after each particle. The turned direction is left for the
 * caller, and the time adds a small offset to size and position.
 * As in the retail code, the glow blend receives the whole particle count as
 * its factor, not a fraction from 0 to 1.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1B1E28.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float speed;             /* 0x00 */
    float arcMin;            /* 0x04 */
    float arcMax;            /* 0x08 */
    float step;              /* 0x0C */
    float sizeMin;           /* 0x10 */
    float sizeMax;           /* 0x14 */
    float sizeRatio;         /* 0x18 */
    float lifeMin;           /* 0x1C */
    float lifeMax;           /* 0x20 */
    float spinMax;           /* 0x24 */
    unsigned int colorFrom;  /* 0x28 */
    unsigned int colorTo;    /* 0x2C */
    unsigned int glowFrom;   /* 0x30 */
    unsigned int glowTo;     /* 0x34 */
} Spitfire_EmitterConfig;

typedef struct {
    Vec3 pos;                /* 0x00 */
    Vec3 velocity;           /* 0x0C */
    unsigned int color;      /* 0x18 */
    unsigned int glow;       /* 0x1C */
    int age;                 /* 0x20 */
    float rate;              /* 0x24 */
    float turn;              /* 0x28 */
    float spin;              /* 0x2C */
    float size;              /* 0x30 */
    float width;             /* 0x34 */
    int alpha;               /* 0x38 */
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int fptoui(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(Vec3 *out, const Vec3 *v, const Vec3 *n, float sine, float cosine);

static __inline__ float RandomFloat(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static __inline__ const unsigned int *Max(const unsigned int *a, const unsigned int *b)
{
    return *b < *a ? a : b;
}

static __inline__ void Scale(Vec3 *d, const Vec3 *v, float k)
{
    d->x = k * v->x;
    d->y = k * v->y;
    d->z = k * v->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Rotate(Vec3 *v, const Vec3 *axis, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    RotateVec3__FP4VEC3PC4VEC3T1ff(v, v, axis, s, c);
}

void Spitfire_EmitSpinWhip__FiPC22Spitfire_EmitterConfigPC4VEC3T2P4VEC3f(int system, const Spitfire_EmitterConfig *config,
    const Vec3 *position, const Vec3 *axis, Vec3 *direction, float time)
{
    float steps = RandomRange(config->arcMin, config->arcMax) / config->step;
    unsigned int least = 1;
    unsigned int wanted = fptoui(steps);
    unsigned int count = *Max(&least, &wanted);
    float part = 1.0f / (float)count;
    float extra = (time - 30.0f) / 60.0f * 0.18f;
    int emitted;

    while (count != 0) {
        Particle *particles = PAR_Emit__FPiii(&emitted, system, count);
        Particle *end;
        Particle *p;
        unsigned int i;

        if (emitted == 0)
            break;
        end = particles + emitted;
        for (p = particles, i = 0; p != end; p++, i++) {
            p->glow = COLOR_Lerp__FUiUif(config->glowFrom, config->glowTo, count);
            p->color = COLOR_Lerp__FUiUif(config->colorFrom, config->colorTo, RandomFloat());
            p->age = 0;
            p->rate = 1.0f / (RandomRange(config->lifeMin, config->lifeMax) * 50.0f);
            p->turn = RandomRange(-3.14159274f, 3.14159274f);
            p->size = RandomRange(config->sizeMin, config->sizeMax) + extra;
            p->width = p->size * config->sizeRatio;
            p->spin = RandomRange(0.0f, config->spinMax);
            p->alpha = p->glow >> 24;
            Scale(&p->velocity, direction, config->speed);
            AddScaled(&p->pos, position, direction, config->speed * ((count - i) * part) + extra);
            Rotate(direction, axis, config->step);
        }
        count -= emitted;
    }
}
