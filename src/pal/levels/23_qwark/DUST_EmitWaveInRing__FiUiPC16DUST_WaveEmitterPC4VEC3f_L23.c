/* DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f -- 900 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a ring of smoke puffs around a point; each puff starts on the circle and moves outward in a random
 * direction, with every other property picked at random from the emitter's ranges.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);

typedef struct DUST_Config {
    float size0, size1;                     /* 0x00 */
    float start0, start1;                   /* 0x08 */
    float life0, life1;                     /* 0x10 */
    float speed0, speed1;                   /* 0x18 */
    float drag;                             /* 0x20 */
    float spin;                             /* 0x24 */
    union {
        unsigned int color;                 /* 0x28 */
        unsigned char channel[4];
    } tint;
} DUST_Config;

typedef struct DUST_WaveEmitter {
    float drag0, drag1;                     /* 0x00 */
    float delay0, delay1;                   /* 0x08 */
    float lift0, lift1;                     /* 0x10 */
    float rise0, rise1;                     /* 0x18 */
    const DUST_Config *config;              /* 0x20 */
} DUST_WaveEmitter;

typedef struct SMOKE_Particle {
    unsigned int color;                     /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 vel;                               /* 0x10 */
    float time;                             /* 0x1C */
    float rate;                             /* 0x20 */
    float angle;                            /* 0x24 */
    float size0;                            /* 0x28 */
    float size1;                            /* 0x2C */
    float gravity;                          /* 0x30 */
    float spin;                             /* 0x34 */
    float drag;                             /* 0x38 */
    float delay;                            /* 0x3C */
    int alpha;                              /* 0x40 */
    float lift;                             /* 0x44 */
} SMOKE_Particle;

extern SMOKE_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.656613e-10f);
}

static __inline__ void VEC_AddScaled(VEC3 *dst, const VEC3 *a, const VEC3 *b, float scale)
{
    dst->x = a->x + b->x * scale;
    dst->y = a->y + b->y * scale;
    dst->z = a->z + b->z * scale;
}

void DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f(int system, unsigned int wanted, const DUST_WaveEmitter *e,
    const VEC3 *center, float radius)
{
    VEC3 dir;
    int count;
    const DUST_Config *config = e->config;
    float speed = 0.0f;

    dir.y = 0.0f;
    while (wanted != 0) {
        SMOKE_Particle *parts = PAR_Emit__FPiii(&count, system, wanted);
        SMOKE_Particle *p;
        SMOKE_Particle *end;

        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float angle;

            p->color = config->tint.color;
            p->time = 0.0f;
            p->rate = 1.0f / (RandRange(config->life0, config->life1) * 50.0f);
            p->angle = RandRange(0.0f, 6.2831855f);
            p->size0 = RandRange(config->size0, config->size1);
            p->size1 = RandRange(config->start0, config->start1);
            p->spin = RandRange(0.0f, config->spin);
            p->gravity = config->drag;
            p->drag = RandRange(e->drag0, e->drag1);
            p->delay = RandRange(e->delay0, e->delay1);
            p->alpha = config->tint.channel[3];
            p->lift = RandRange(e->lift0, e->lift1);
            speed = RandRange(config->speed0, config->speed1);
            angle = 2.0f * (rand() * 4.656613e-10f) * 3.1415927f;
            dir.x = cosf(angle);
            dir.z = sinf(angle);
            p->vel.x = speed * dir.x;
            p->vel.z = speed * dir.z;
            p->vel.y = RandRange(e->rise0, e->rise1);
            VEC_AddScaled(&p->pos, center, &dir, radius);
        }
        wanted -= count;
    }
}
