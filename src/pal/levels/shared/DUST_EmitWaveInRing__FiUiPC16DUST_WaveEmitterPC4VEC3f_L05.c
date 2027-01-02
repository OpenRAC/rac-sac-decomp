/* DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f -- 2476 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a ring of smoke puffs around a point; each puff starts on the circle and moves outward in a random
 * direction, with every other property picked at random from the emitter's ranges. The unit also
 * holds the particle system that follows it in the original file.
 *
 * As in the retail code, the speed starts at 0 and that value is overwritten before it is read.
 *
 * That second function draws beams: each beam ages, flickers between visible and hidden times, scrolls its texture and is
 * drawn as a flat strip that faces the eye. The retail adds 0 to the scroll for the first texture coordinate
 * and tests the sign of the flicker time twice.
 * Adapted from rac-sac-decomp src/levels/23_qwark/DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f_L23.c.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);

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

/* One segment of a beam; both ends turn towards the camera on their own. */
typedef struct BeamConfig {
    float width;                            /* 0x00 */
    char pad_04[8];
    float onTime0, onTime1;                 /* 0x0C */
    float offTime0, offTime1;               /* 0x14 */
    float scroll;                           /* 0x1C */
    float length;                           /* 0x20: in texture coordinates */
    int fadeStep;                           /* 0x24 */
} BeamConfig;

typedef struct BeamOwner {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
} BeamOwner;

typedef struct BeamParticle {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float life;                             /* 0x18 */
    float flicker;                          /* 0x1C: below zero while the other half of the texture shows */
    float flickerEnd;                       /* 0x20 */
    float scroll;                           /* 0x24 */
    int unk_28;                             /* 0x28 */
    BeamOwner *owner;                       /* 0x2C */
    union {
        unsigned int color;                 /* 0x30 */
        unsigned char channel[4];
    } tint;
    const BeamConfig *config;               /* 0x34 */
    unsigned char fading;                   /* 0x38 */
} BeamParticle;

typedef struct BeamVertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    float x, y, z;                          /* 0x0C */
} BeamVertex;

typedef struct BeamView {
    char pad_00[0x70];
    VEC3 eye;                               /* 0x70 */
} BeamView;

typedef struct BeamContext {
    const BeamView *view;                   /* 0x00 */
} BeamContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

#define PUT_BEAM_VERTEX(vertex, U, V, COLOR, X, Y, Z) \
    do { \
        BeamVertex *out = (vertex); \
        out->u = (U); \
        out->v = (V); \
        out->color = (COLOR); \
        out->x = (X); \
        out->y = (Y); \
        out->z = (Z); \
    } while (0)

/* Works out the four corners of a beam that is turned towards the eye: at each end the beam's axis is crossed
 * with the way from the eye to that end, and the result is scaled to the beam's half width. Reads start, end and
 * axis, sets the start and end corners, and jumps to SKIP when the eye looks straight along the beam. */
#define FIND_BEAM_CORNERS(EYE, WIDTH, SKIP) \
    do { \
        float startToX, startToY, startToZ, endToX, endToY, endToZ; \
        float startSideX, startSideY, startSideZ, endSideX, endSideY, endSideZ; \
        float startOffX, startOffY, startOffZ, endOffX, endOffY, endOffZ; \
        float startLength, endLength, startScale, endScale; \
\
        startToX = startX - (EYE)->x; \
        startToY = startY - (EYE)->y; \
        startToZ = startZ - (EYE)->z; \
        startSideX = startToY * axisZ - startToZ * axisY; \
        startSideY = startToZ * axisX - startToX * axisZ; \
        startSideZ = startToX * axisY - startToY * axisX; \
        startLength = startSideX * startSideX + startSideY * startSideY + startSideZ * startSideZ; \
        if (startLength < 1.0f / 1048576.0f) { \
            goto SKIP; \
        } \
        endToX = endX - (EYE)->x; \
        endToY = endY - (EYE)->y; \
        endToZ = endZ - (EYE)->z; \
        endSideX = endToY * axisZ - endToZ * axisY; \
        endSideY = endToZ * axisX - endToX * axisZ; \
        endSideZ = endToX * axisY - endToY * axisX; \
        endLength = endSideX * endSideX + endSideY * endSideY + endSideZ * endSideZ; \
        if (endLength < 1.0f / 1048576.0f) { \
            goto SKIP; \
        } \
        startScale = (WIDTH) * (1.0f / sqrtf(startLength)); \
        startOffX = startSideX * startScale; \
        startOffY = startSideY * startScale; \
        startOffZ = startSideZ * startScale; \
        endScale = (WIDTH) * (1.0f / sqrtf(endLength)); \
        endOffX = endSideX * endScale; \
        endOffY = endSideY * endScale; \
        endOffZ = endSideZ * endScale; \
        startLowX = startX - startOffX; \
        startLowY = startY - startOffY; \
        startLowZ = startZ - startOffZ; \
        startHighX = startX + startOffX; \
        startHighY = startY + startOffY; \
        startHighZ = startZ + startOffZ; \
        endLowX = endX - endOffX; \
        endLowY = endY - endOffY; \
        endLowZ = endZ - endOffZ; \
        endHighX = endX + endOffX; \
        endHighY = endY + endOffY; \
        endHighZ = endZ + endOffZ; \
    } while (0)

/* Writes the strip of a beam; the first and the last corner are doubled to part it from its neighbours. */
#define PUT_BEAM_STRIP(vertex, U0, V0, U1, V1, COLOR) \
    do { \
        PUT_BEAM_VERTEX(&(vertex)[0], U0, V0, COLOR, startLowX, startLowY, startLowZ); \
        PUT_BEAM_VERTEX(&(vertex)[1], U0, V0, COLOR, startLowX, startLowY, startLowZ); \
        PUT_BEAM_VERTEX(&(vertex)[2], U0, V1, COLOR, startHighX, startHighY, startHighZ); \
        PUT_BEAM_VERTEX(&(vertex)[3], U1, V0, COLOR, endLowX, endLowY, endLowZ); \
        PUT_BEAM_VERTEX(&(vertex)[4], U1, V1, COLOR, endHighX, endHighY, endHighZ); \
        PUT_BEAM_VERTEX(&(vertex)[5], U1, V1, COLOR, endHighX, endHighY, endHighZ); \
    } while (0)

/* Updates the beams of a group and writes a strip of six vertices for each; returns the vertices written. */
int func_L05_0ED190(BeamVertex *vertices, int vertexCount, PAR_Group *group, const BeamContext *context)
{
    BeamVertex *vertex = vertices;
    BeamVertex *lastVertex = vertices + vertexCount;
    const VEC3 *eye = &context->view->eye;
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        BeamParticle *p;
        BeamParticle *end;
        int left = lastVertex - vertex;

        if (left < node->count * 6) {
            node->count = left / 6;
            if (node->count == 0) {
                continue;
            }
        }
        p = (BeamParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const BeamConfig *config = p->config;
            float startX, startY, startZ, endX, endY, endZ;
            float axisX, axisY, axisZ, width;
            float startHighX, startHighY, startHighZ, startLowX, startLowY, startLowZ;
            float endHighX, endHighY, endHighZ, endLowX, endLowY, endLowZ;
            float u0, u1, v0, v1;
            unsigned int color;

            if (p->life <= 0.0f) {
                *p = *--end;
                continue;
            }
            if (p->owner != 0 && !(p->owner->flags & 1)) {
                p->owner = 0;
                p->fading = 1;
            }
            if (p->fading) {
                int alpha = p->tint.channel[3];

                alpha -= config->fadeStep;
                if (alpha <= 0) {
                    p->life = 0.0f;
                    alpha = 0;
                }
                p->tint.color = (p->tint.color & 0xFFFFFF) | (alpha << 24);
            }
            p->life -= 1.0f;
            p->scroll += config->scroll;
            if (--p->flicker < p->flickerEnd) {
                p->flicker = RandRange(config->onTime0, config->onTime1);
                p->flickerEnd = -RandRange(config->offTime0, config->offTime1);
            }
            width = config->width;
            endX = p->end.x;
            startX = p->start.x;
            axisX = endX - startX;
            endY = p->end.y;
            startY = p->start.y;
            axisY = endY - startY;
            endZ = p->end.z;
            startZ = p->start.z;
            axisZ = endZ - startZ;
            FIND_BEAM_CORNERS(eye, width, next);
            u0 = p->scroll + 0.0f;
            v0 = p->flicker >= 0.0f ? 0.0f : 0.5f;
            u1 = config->length + p->scroll;
            v1 = p->flicker >= 0.0f ? 0.5f : 1.0f;
            color = p->tint.color;
            PUT_BEAM_STRIP(vertex, u0, v0, u1, v1, color);
            vertex += 6;
next:
            p++;
        } while (p != end);
        node->count = end - ((BeamParticle *)node->data + node->first);
    }
    return vertex - vertices;
}
