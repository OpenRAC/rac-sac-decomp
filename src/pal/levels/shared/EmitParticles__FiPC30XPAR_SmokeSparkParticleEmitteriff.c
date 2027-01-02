/* EmitParticles__FiPC30XPAR_SmokeSparkParticleEmitteriff -- 1760 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits smoking sparks in random directions around a point. The second function
 * ages the smoke trails of a group, removes the dead ones and writes the others
 * to a vertex buffer as rows of screen sprites that grow along the trail.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct XPAR_SmokeSparkParticleEmitter {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float sizeMin;                          /* 0x10 */
    float sizeMax;                          /* 0x14 */
    float lifeMin;                          /* 0x18 */
    float lifeMax;                          /* 0x1C */
    float speedMin;                         /* 0x20 */
    float speedMax;                         /* 0x24 */
    float scale28;                          /* 0x28 */
    float scale2C;                          /* 0x2C */
    float scale30;                          /* 0x30 */
    float scale34;                          /* 0x34 */
    float unk_38;                           /* 0x38 */
    unsigned int color;                     /* 0x3C */
} XPAR_SmokeSparkParticleEmitter;

typedef struct SmokeSpark {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    unsigned char frame;                    /* 0x24 */
    float size28;                           /* 0x28 */
    float size2C;                           /* 0x2C */
    float size30;                           /* 0x30 */
    float size34;                           /* 0x34 */
    float unk_38;                           /* 0x38 */
} SmokeSpark;

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
} ParBlock;

typedef ParBlock PAR_Group;

/* The camera of the frame being drawn. */
typedef struct Camera {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    float centerZ;                          /* 0xC8 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} Camera;

typedef struct RenderContext {
    const Camera *camera;                   /* 0x00 */
    int textureSize;                        /* 0x04, width and height as two shorts */
} RenderContext;

/* A row of puffs along the path of a spark. */
typedef struct SmokeTrail {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float opacity;                          /* 0x20 */
    unsigned int color;                     /* 0x24 */
    float size;                             /* 0x28 */
    int count;                              /* 0x2C */
    float sizeStep;                         /* 0x30 */
    float timeStep;                         /* 0x34 */
} SmokeTrail;

/* One corner of a screen sprite. */
typedef struct SpriteVertex {
    int uv;                                 /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
} SpriteVertex;

extern int rand(void);
extern float fabsf(float x);
extern SmokeSpark *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float seed0, float seed1);

int func_L03_16EB30(SpriteVertex *out, int room, PAR_Group *group, const RenderContext *context);

/* A random number from 0 to 1. */
static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * Random();
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

/* Writes one corner of a sprite. */
#define PUT_VERTEX(vertex, uvValue, rgba, px, py, pz) \
    do { \
        SpriteVertex *v = (vertex); \
        v->uv = (uvValue); \
        v->x = (px); \
        v->y = (py); \
        v->z = (pz); \
        v->color = (rgba); \
    } while (0)

void EmitParticles__FiPC30XPAR_SmokeSparkParticleEmitteriff(int system, const XPAR_SmokeSparkParticleEmitter *emitter,
    int wanted, float age, float step)
{
    int count;

    while (wanted > 0) {
        SmokeSpark *sparks = PAR_Emit__FPiii(&count, system, wanted);
        SmokeSpark *p;
        SmokeSpark *end;

        if (count == 0) {
            break;
        }
        end = sparks + count;
        for (p = sparks; p != end; p++) {
            VEC3 dir;
            float speed = RandomRange(emitter->speedMin, emitter->speedMax);
            float life = RandomRange(emitter->lifeMin, emitter->lifeMax);
            float size = RandomRange(emitter->sizeMin, emitter->sizeMax);
            float radius = Random() * emitter->radius;
            float seed0 = rand();
            float seed1 = rand();

            MU_RandSeedDirectionVec3__FP4VEC3ff(&dir, seed0, seed1);
            speed *= 1.0f / 25.0f;
            p->time = 0.0f;
            p->rate = 1.0f / life;
            p->pos.x = emitter->center.x + dir.x * radius;
            p->pos.y = emitter->center.y + dir.y * radius;
            p->pos.z = emitter->center.z + dir.z * radius;
            Scale(&p->vel, &dir, speed);
            p->color = emitter->color;
            p->frame = (rand() >> 8) & 0xF;
            p->size28 = size * emitter->scale28;
            p->size2C = size * emitter->scale2C;
            p->size30 = size * emitter->scale30;
            p->size34 = size * emitter->scale34;
            p->unk_38 = emitter->unk_38;
        }
        wanted -= count;
    }
}

int func_L03_16EB30(SpriteVertex *out, int room, PAR_Group *group, const RenderContext *context)
{
    SpriteVertex *vertex = out;
    const Camera *camera = context->camera;
    int textureSize = context->textureSize;
    float centerX = camera->centerX;
    float centerY = camera->centerY;
    float centerZ = camera->centerZ;
    float limitX = camera->limitX;
    float limitY = camera->limitY;
    float scaleX = camera->scaleX;
    float scaleY = camera->scaleY;
    float m00 = camera->m[0][0];
    float m01 = camera->m[0][1];
    float m02 = camera->m[0][2];
    float m03 = camera->m[0][3];
    float m10 = camera->m[1][0];
    float m11 = camera->m[1][1];
    float m12 = camera->m[1][2];
    float m13 = camera->m[1][3];
    float m20 = camera->m[2][0];
    float m21 = camera->m[2][1];
    float m22 = camera->m[2][2];
    float m23 = camera->m[2][3];
    float m30 = camera->m[3][0];
    float m31 = camera->m[3][1];
    float m32 = camera->m[3][2];
    float m33 = camera->m[3][3];
    ParBlock *block;

    room >>= 1;
    for (block = group->next; block != group; block = block->next) {
        SmokeTrail *p = (SmokeTrail *)block->data + block->start;
        SmokeTrail *last = p + block->count;

        do {
            float life = p->life;

            if (life <= 0.0f) {
                *p = *--last;
            } else {
                unsigned int color = p->color | ((int)Min(p->opacity * life, 255.9f) << 24);
                float posX = p->pos.x;
                float posY = p->pos.y;
                float posZ = p->pos.z;
                float velX = p->vel.x;
                float velY = p->vel.y;
                float velZ = p->vel.z;
                float size = p->size;
                int count = p->count;
                float sizeStep = p->sizeStep;
                float timeStep = p->timeStep;
                float x, y, z, stepX, stepY, stepZ;

                p->life = life - p->rate;
                if (room < count) {
                    last = p;
                    break;
                }
                room -= count;
                x = posX + velX * life;
                y = posY + velY * life;
                z = posZ + velZ * life;
                stepX = velX * timeStep;
                stepY = velY * timeStep;
                stepZ = velZ * timeStep;
                while (1) {
                    /* Draws one puff, unless it is behind the camera or off the screen. */
                    do {
                        float screenX = x * m00 + y * m10 + z * m20 + m30;
                        float screenY = x * m01 + y * m11 + z * m21 + m31;
                        float screenZ = x * m02 + y * m12 + z * m22 + m32;
                        float w = x * m03 + y * m13 + z * m23 + m33;
                        float inv, cardX, cardY, cardZ, halfW, halfH, edgeX, edgeY;
                        int left, top, right, bottom, depth;

                        if (w < 0.1f) {
                            goto next;
                        }
                        inv = 1.0f / w;
                        cardX = screenX * inv;
                        cardY = screenY * inv;
                        cardZ = screenZ * inv;
                        halfW = scaleX * (size * inv);
                        halfH = scaleY * (size * inv);
                        left = centerX + cardX - halfW;
                        top = centerY + cardY - halfH;
                        right = centerX + cardX + halfW;
                        bottom = centerY + cardY + halfH;
                        depth = centerZ + cardZ;
                        edgeX = fabsf(cardX) - halfW;
                        edgeY = fabsf(cardY) - halfH;
                        if (limitX < edgeX || limitY < edgeY) {
                            goto next;
                        }
                        PUT_VERTEX(&vertex[0], 0, color, left, top, depth);
                        PUT_VERTEX(&vertex[1], textureSize, color, right, bottom, depth);
                        vertex += 2;
                    } while (0);
next:
                    if (--count == 0) {
                        break;
                    }
                    size += sizeStep;
                    x += stepX;
                    y += stepY;
                    z += stepZ;
                }
                p++;
            }
        } while (p != last);
        block->count = last - ((SmokeTrail *)block->data + block->start);
    }
    return vertex - out;
}
