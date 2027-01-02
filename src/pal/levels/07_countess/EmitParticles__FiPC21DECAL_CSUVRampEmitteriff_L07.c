/* EmitParticles__FiPC21DECAL_CSUVRampEmitteriff -- 2240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits flat decals at random places inside a ring, each one turned so that its edges follow the ring.
 */

typedef struct { float x, y, z; } VEC3;

/* Particle emitters and particle group renderers. */
typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10, in the group header only */
} PAR_Block;

typedef struct ViewInfo {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x30];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    char pad_C8[4];
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} ViewInfo;

typedef struct PAR_DrawContext {
    ViewInfo *view;                         /* 0x00 */
    unsigned short tilesX;                  /* 0x04 */
    unsigned short tilesY;                  /* 0x06 */
} PAR_DrawContext;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

typedef struct DECAL_Life {
    float life0;                            /* 0x00 */
    float unused04;
    float size0;                            /* 0x08 */
    char pad_0C[0xC];
    float lifeRange;                        /* 0x18 */
    float sizeRange;                        /* 0x1C */
} DECAL_Life;

typedef struct DECAL_Ring {
    char pad_00[8];
    float areaMin;                          /* 0x08 */
    float areaRange;                        /* 0x0C */
} DECAL_Ring;

typedef struct DECAL_CSUVRampEmitter {
    const DECAL_Life *config;               /* 0x00 */
    const DECAL_Ring *ring;                 /* 0x04 */
    const VEC3 *center;                     /* 0x08 */
    const VEC3 *axisX;                      /* 0x0C */
    const VEC3 *axisY;                      /* 0x10 */
    const void *parent;                     /* 0x14 */
    float u0, u1, v0, v1;                   /* 0x18 */
} DECAL_CSUVRampEmitter;

typedef struct DECAL_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    const DECAL_Life *config;               /* 0x08 */
    int state;                              /* 0x0C */
    VEC3 pos;                               /* 0x10 */
    VEC3 axisX;                             /* 0x1C */
    VEC3 axisY;                             /* 0x28 */
    const void *parent;                     /* 0x34 */
    float u0, u1, v0, v1;                   /* 0x38 */
} DECAL_Particle;

typedef struct CARD_Vertex {
    char bytes[0x14];
} CARD_Vertex;

typedef struct DROP_Config {
    char pad_00[0x20];
    float growAccel, growDecel;             /* 0x20 */
    char pad_28[8];
    float height0, height1;                 /* 0x30 */
    float width0, width1;                   /* 0x38 */
    float fallTime0, fallTime1;             /* 0x40 */
    char pad_48[8];
    float gravity;                          /* 0x50 */
    unsigned int colors[3];                 /* 0x54 */
} DROP_Config;

typedef struct DROP_Particle {
    const DROP_Config *config;              /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    float time;                             /* 0x10 */
    float height, targetHeight, growHeight; /* 0x14 */
    float width, targetWidth, growWidth;    /* 0x20 */
    float groundY;                          /* 0x2C */
    float rate;                             /* 0x30 */
    float speedY;                           /* 0x34 */
    unsigned char falling;                  /* 0x38 */
} DROP_Particle;

extern unsigned int MU_LerpColor__FUiUif(unsigned int a, unsigned int b, float t);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const void *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);
extern DECAL_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(int system, const DECAL_CSUVRampEmitter *e, int wanted, float age, float step)
{
    int count;
    const DECAL_Life *config = e->config;
    const void *parent = e->parent;
    float areaMin = e->ring->areaMin;
    float areaRange = e->ring->areaRange;
    float lifeMin = config->life0;
    float lifeRange = config->lifeRange;
    float sizeMin = config->size0;
    float sizeRange = config->sizeRange;
    float centerX = e->center->x;
    float centerY = e->center->y;
    float centerZ = e->center->z;
    float axisXX = e->axisX->x;
    float axisXY = e->axisX->y;
    float axisXZ = e->axisX->z;
    float axisYX = e->axisY->x;
    float axisYY = e->axisY->y;
    float axisYZ = e->axisY->z;
    float time = age;
    DECAL_Particle *parts;
    DECAL_Particle *p;
    DECAL_Particle *end;

    // DrawDripCards, the renderer that follows, belongs to the same unit.
    rand();
    while (wanted > 0) {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float areaRand = rand();
            float angleRand = rand();
            float lifeRand = rand();
            float sizeRand = rand();
            float angle, area, life, size, cosine, sine, rate, radius;
            float x, y, z;
            float sizeXX, sizeXY, sizeXZ, sizeYX, sizeYY, sizeYZ;

            angle = angleRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            area = areaMin + areaRange * areaRand;
            life = lifeMin + lifeRange * lifeRand;
            size = sizeMin + sizeRange * sizeRand;
            cosine = cosf(angle);
            sine = SineOf(angle, cosine);
            rate = 1.0f / life;
            radius = sqrtf(area);
            x = centerX + (cosine * axisXX + sine * axisYX) * radius;
            y = centerY + (cosine * axisXY + sine * axisYY) * radius;
            z = centerZ + (cosine * axisXZ + sine * axisYZ) * radius;
            sizeXX = size * axisXX;
            sizeXY = size * axisXY;
            sizeXZ = size * axisXZ;
            sizeYX = size * axisYX;
            sizeYY = size * axisYY;
            sizeYZ = size * axisYZ;
            p->time = 1.0f - (1.0f - time) * rate;
            p->rate = rate;
            p->config = config;
            p->state = 0;
            p->parent = parent;
            p->u0 = e->u0;
            p->u1 = e->u1;
            p->v0 = e->v0;
            p->v1 = e->v1;
            VEC_Set(&p->pos, x, y, z);
            VEC_Set(&p->axisX, sizeXX, sizeXY, sizeXZ);
            VEC_Set(&p->axisY, sizeYX, sizeYY, sizeYZ);
            time += step;
        }
        wanted -= count;
    }
}

/* One component of a cross product: a1 * b2 - a2 * b1. */
static __inline__ float CrossTerm(float a1, float a2, float b1, float b2)
{
    return a1 * b2 - a2 * b1;
}

static __inline__ float RandomBetween(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.656613e-10f);
}

/* Draws the drops: each one first swells where it hangs, then falls until it reaches the ground. */
static int DrawDripCards(CARD_Vertex *vertices, int maxVertices, PAR_Block *group, PAR_DrawContext *context)
{
    const VEC3 *eye = &context->view->eye;
    CARD_Vertex *last = vertices + maxVertices;
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        DROP_Particle *p;
        DROP_Particle *end;

        if (block->count * 6u > last - vertices) {
            block->count = (last - vertices) / 6u;
            if (block->count == 0) {
                continue;
            }
        }
        p = (DROP_Particle *)block->parts + block->first;
        end = p + block->count;
        do {
            const DROP_Config *config = p->config;
            unsigned int color;
            float x, y, z, bottomY;
            float dx, dz, topDy, topX, topY, topZ, topLength, lowDy, lowX, lowY, lowZ, lowLength;
            VEC3 pos;

            p->time += p->rate;
            if (p->time > 1.0f) {
                p->time = 1.0f;
            }
            if (p->falling) {
                if (p->time >= 1.0f || p->pos.y <= p->groundY) {
                    end--;
                    *p = *end;
                    continue;
                }
                color = MU_LerpColor__FUiUif(config->colors[1], config->colors[2], p->time);
                p->speedY -= config->gravity;
                p->pos.y += p->speedY;
                GU_AccelDescel__FPffT0fff(&p->width, p->targetWidth, &p->growWidth, config->growAccel, config->growDecel, 1000.0f);
                GU_AccelDescel__FPffT0fff(&p->height, p->targetHeight, &p->growHeight, config->growAccel, config->growDecel, 1000.0f);
            } else {
                color = MU_LerpColor__FUiUif(config->colors[0], config->colors[1], p->time);
                GU_AccelDescel__FPffT0fff(&p->width, p->targetWidth, &p->growWidth, config->growAccel, config->growDecel, 1000.0f);
                GU_AccelDescel__FPffT0fff(&p->height, p->targetHeight, &p->growHeight, config->growAccel, config->growDecel, 1000.0f);
                if (p->time >= 1.0f) {
                    p->time = 0.0f;
                    p->falling = 1;
                    p->rate = 1.0f / (RandomBetween(config->fallTime0, config->fallTime1) * 25.0f);
                    p->growWidth = 0.0f;
                    p->growHeight = 0.0f;
                    p->targetWidth = RandomBetween(config->width0, config->width1);
                    p->targetHeight = RandomBetween(config->height0, config->height1);
                }
            }
            x = p->pos.x;
            y = p->pos.y;
            bottomY = y - p->height;
            z = p->pos.z;
            // An upright card seen from right above or below has no side: it is left out.
            do {
                dx = x - eye->x;
                topDy = y - eye->y;
                dz = z - eye->z;
                topX = CrossTerm(topDy, dz, -1.0f, 0.0f);
                topY = CrossTerm(dz, dx, 0.0f, 0.0f);
                topZ = CrossTerm(dx, topDy, 0.0f, -1.0f);
                topLength = topX * topX + topY * topY + topZ * topZ;
                if (topLength < 9.5367432e-7f) {
                    goto next;
                }
                lowDy = bottomY - eye->y;
                lowX = CrossTerm(lowDy, dz, -1.0f, 0.0f);
                lowY = CrossTerm(dz, dx, 0.0f, 0.0f);
                lowZ = CrossTerm(dx, lowDy, 0.0f, -1.0f);
                lowLength = lowX * lowX + lowY * lowY + lowZ * lowZ;
                if (lowLength < 9.5367432e-7f) {
                    goto next;
                }
                topLength = sqrtf(topLength);
                lowLength = sqrtf(lowLength);
            } while (0);
            pos.x = x;
            pos.y = y;
            pos.z = z;
            DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), p->width, p->height, color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
        next:
            p++;
        } while (p != end);
        block->count = end - ((DROP_Particle *)block->parts + block->first);
    }
    return 0;
}
