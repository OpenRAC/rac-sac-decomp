/* DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f -- 2048 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a ring of smoke puffs around a point; each puff starts on the circle and moves outward in a random
 * direction, with every other property picked at random from the emitter's ranges. The function that
 * follows grows, fades and turns the cards of another particle group around its center and draws them.
 * As in the retail code, the first texture coordinates are zero divided by the size of the texture,
 * which is always zero, and the size of a card starts at one although every path sets it afterwards.
 * The speed of the puffs also starts at zero and is set for each puff before it is used.
 * Adapted from rac-sac-decomp src/levels/23_qwark/DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f_L23.c.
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

typedef struct PAR_UpdateAndTesselateContext {
    const void *render;                     /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

typedef struct RingConfig {
    unsigned int color0, color1, color2;    /* 0x00 */
    float size0, size1, size2;              /* 0x0C */
} RingConfig;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
    VEC3 center;                            /* 0x14 */
    float radius;                           /* 0x20 */
    const RingConfig *config;               /* 0x24 */
} PAR_Group;

typedef struct RingParticle {
    VEC3 dir;                               /* 0x00 */
    float time;                             /* 0x0C */
    float growRate;                         /* 0x10 */
    float fadeRate;                         /* 0x14 */
    float startRadius;                      /* 0x18 */
    float cosine, sine;                     /* 0x1C */
    float spinCosine, spinSine;             /* 0x24 */
    unsigned char fading;                   /* 0x2C */
} RingParticle;

typedef struct Vertex {
    unsigned int data[4];
} Vertex;

extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *render, const VEC3 *pos,
    unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused,
    float u0, float u1, float v0, float v1);

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void VEC_Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static int func_L08_0E1318(Vertex *verts, int room, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    Vertex *vertsEnd = verts + room;
    unsigned int uv1 = context->width | (context->height << 16);
    const RingConfig *config = group->config;
    float centerX = group->center.x;
    float centerY = group->center.y;
    float centerZ = group->center.z;
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        RingParticle *p;
        RingParticle *end;

        if (vertsEnd - verts < node->count * 6) {
            node->count = (vertsEnd - verts) / 6;
            if (node->count == 0) {
                continue;
            }
        }
        p = (RingParticle *)node->data + node->first;
        end = p + node->count;
        do {
            float x, y, z, cosA, sinA;
            float size = 1.0f;
            float c, s, dc, ds;
            unsigned int color;
            VEC3 pos;

            if (p->fading) {
                float t = p->time + p->fadeRate;

                p->time = t;
                if (t >= 1.0f) {
                    *p = *--end;
                    continue;
                }
                x = p->dir.x * group->radius + centerX;
                y = p->dir.y * group->radius + centerY;
                z = p->dir.z * group->radius + centerZ;
                size = Lerp(config->size1, config->size2, t);
                color = MU_LerpColor__FUiUif(config->color1, config->color2, t);
            } else {
                float t = p->time + p->growRate;

                p->time = t;
                if (t >= 1.0f) {
                    p->time = 0.0f;
                    p->fading = 1;
                    x = p->dir.x * group->radius + centerX;
                    y = p->dir.y * group->radius + centerY;
                    z = p->dir.z * group->radius + centerZ;
                    size = Lerp(config->size1, config->size2, 0.0f);
                    color = MU_LerpColor__FUiUif(config->color1, config->color2, 0.0f);
                } else {
                    float radius = Lerp(p->startRadius, group->radius, t);

                    x = p->dir.x * radius + centerX;
                    y = p->dir.y * radius + centerY;
                    z = p->dir.z * radius + centerZ;
                    size = Lerp(config->size0, config->size1, t);
                    color = MU_LerpColor__FUiUif(config->color0, config->color1, t);
                }
            }
            c = p->cosine;
            s = p->sine;
            dc = p->spinCosine;
            ds = p->spinSine;
            cosA = c * dc - s * ds;
            sinA = s * dc + c * ds;
            p->sine = sinA;
            p->cosine = cosA;
            VEC_Set(&pos, x, y, z);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosA, sinA, 0,
                0.0f / (float)context->width, (float)(uv1 & 0xFFFF) / (float)context->width,
                0.0f / (float)context->height, (float)((uv1 >> 16) & 0xFFFF) / (float)context->height);
            p++;
        } while (p != end);
        node->count = end - ((RingParticle *)node->data + node->first);
    }
    return 0;
}
