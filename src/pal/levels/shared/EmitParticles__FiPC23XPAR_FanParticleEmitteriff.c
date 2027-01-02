/* EmitParticles__FiPC23XPAR_FanParticleEmitteriff -- 976 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a burst of fan particles with random direction, speed, life, size,
 * orientation and spin taken from the emitter's ranges, until the wanted
 * number is reached or the pool is full.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0C2218.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct XPAR_FanParticleEmitter {
    VEC3 pos;        /* 0x00 */
    float radius;    /* 0x0C */
    float size_min;  /* 0x10 */
    float size_max;  /* 0x14 */
    float life_min;  /* 0x18 */
    float life_max;  /* 0x1C */
    float speed_min; /* 0x20 */
    float speed_max; /* 0x24 */
    float gravity;   /* 0x28 */
    float scale_min; /* 0x2C */
    float scale_max; /* 0x30 */
    float spin_min;  /* 0x34 */
    float spin_max;  /* 0x38 */
    int color;       /* 0x3C */
} XPAR_FanParticleEmitter;

typedef struct FanParticle {
    float age;      /* 0x00 */
    float age_step; /* 0x04 */
    VEC3 pos;       /* 0x08 */
    VEC3 velocity;  /* 0x14 */
    float gravity;  /* 0x20 */
    int color;      /* 0x24 */
    float size;     /* 0x28 */
    float axis_x;   /* 0x2C */
    float axis_y;   /* 0x30 */
    float spin_cos; /* 0x34 */
    float spin_sin; /* 0x38 */
} FanParticle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * Random();
}

static __inline__ float RandomSign(void)
{
    return 1 - (rand() & 2);
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float seed = rand();

    MU_RandSeedDirectionVec3__FP4VEC3ff(out, seed, rand());
}

static __inline__ void Scale(VEC3 *out, float s, VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void CosSin(float angle, float *c, float *s)
{
    float cosine = cosf(angle);
    float squared = 1.0f - cosine * cosine;
    float sine = sqrtf(squared);

    if (angle < 0.0f)
        sine = -sine;
    *s = sine;
    *c = cosine;
}

void EmitParticles__FiPC23XPAR_FanParticleEmitteriff(int system, XPAR_FanParticleEmitter *emitter, int count, float start, float interval)
{
    while (count > 0) {
        int emitted;
        FanParticle *first = PAR_Emit__FPiii(&emitted, system, count);
        FanParticle *end;
        FanParticle *p;

        if (emitted == 0)
            break;
        end = first + emitted;
        for (p = first; p != end; p++) {
            float speed = RandomRange(emitter->speed_min, emitter->speed_max);
            float life = RandomRange(emitter->life_min, emitter->life_max);
            float size = RandomRange(emitter->size_min, emitter->size_max);
            float distance = Random() * emitter->radius;
            float scale = RandomRange(emitter->scale_min, emitter->scale_max);
            float angle = RandomRange(-3.1415927f, 3.1415927f);
            float spin = RandomRange(emitter->spin_min, emitter->spin_max) * RandomSign();
            float cosine;
            float sine;
            VEC3 dir;

            RandomDirection(&dir);
            p->age = 0.0f;
            p->age_step = 1.0f / life;
            speed *= 1.0f / 25.0f;
            p->pos.x = emitter->pos.x + dir.x * distance;
            p->pos.y = emitter->pos.y + dir.y * distance;
            p->pos.z = emitter->pos.z + dir.z * distance;
            Scale(&p->velocity, speed, &dir);
            p->gravity = emitter->gravity * (1.0f / 25.0f) * (1.0f / 25.0f);
            p->color = emitter->color;
            p->size = size;
            CosSin(angle, &cosine, &sine);
            p->axis_x = scale * cosine;
            p->axis_y = scale * sine;
            CosSin(spin * (1.0f / 25.0f), &p->spin_cos, &p->spin_sin);
        }
        count -= emitted;
    }
}
