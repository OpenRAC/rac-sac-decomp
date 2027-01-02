/* DUST_EmitWaveInLine__FiUiPC16DUST_WaveEmitterPC4VEC3N23 -- 1136 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits dust puffs at random points of a line; each puff moves to one side of the line or
 * the other, with every other property picked at random from the emitter's ranges.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_1053E0.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct DUST_Config {
    float size0, size1;             /* 0x00 */
    float start0, start1;           /* 0x08 */
    float life0, life1;             /* 0x10 */
    float speed0, speed1;           /* 0x18 */
    float drag;                     /* 0x20 */
    float spin;                     /* 0x24 */
    union {
        unsigned int color;         /* 0x28 */
        unsigned char channel[4];
    } tint;
} DUST_Config;

typedef struct DUST_WaveEmitter {
    float drag0, drag1;             /* 0x00 */
    float delay0, delay1;           /* 0x08 */
    float lift0, lift1;             /* 0x10 */
    float rise0, rise1;             /* 0x18 */
    const DUST_Config *config;      /* 0x20 */
} DUST_WaveEmitter;

typedef struct SMOKE_Particle {
    unsigned int color;             /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    VEC3 vel;                       /* 0x10 */
    int time;                       /* 0x1C */
    float rate;                     /* 0x20 */
    float angle;                    /* 0x24 */
    float size0;                    /* 0x28 */
    float size1;                    /* 0x2C */
    float gravity;                  /* 0x30 */
    float spin;                     /* 0x34 */
    float drag;                     /* 0x38 */
    float delay;                    /* 0x3C */
    int alpha;                      /* 0x40 */
    float lift;                     /* 0x44 */
} SMOKE_Particle;

extern float sqrtf(float x);
extern int rand(void);
extern SMOKE_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * Random01();
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

void DUST_EmitWaveInLine__FiUiPC16DUST_WaveEmitterPC4VEC3N23(int system, unsigned int wanted,
    const DUST_WaveEmitter *e, const VEC3 *start, const VEC3 *end, const VEC3 *up)
{
    VEC3 unit;
    VEC3 line;
    VEC3 side;
    int count;
    const DUST_Config *config = e->config;
    SMOKE_Particle *parts;
    SMOKE_Particle *last;
    SMOKE_Particle *p;
    float inverse;
    float speed;

    Subtract(&line, end, start);
    inverse = 1.0f / Sqrt(Dot(&line, &line));
    Scale(&unit, &line, inverse);
    Cross(&side, up, &unit);
    while (wanted != 0 && (parts = PAR_Emit__FPiii(&count, system, wanted), count != 0)) {
        last = parts + count;
        for (p = parts; p != last; p++) {
            p->color = config->tint.color;
            p->time = 0;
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
            if (rand() & 1)
                Scale(&p->vel, &side, speed);
            else
                Scale(&p->vel, &side, -speed);
            p->vel.y += RandRange(e->rise0, e->rise1);
            AddScaled(&p->pos, start, &line, RandRange(0.0f, 1.0f));
        }
        wanted -= count;
    }
}
