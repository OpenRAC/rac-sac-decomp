/* GENPAR_SnowEmit__FiPC17GENPAR_SnowConfigPC22GENPAR_RectangleVolumePC4VEC3iff -- 2840 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits snow over a rectangle. Each one follows the velocity of the caller, falls and turns at a random speed one way or the other. The second routine updates and draws the particles of the system declared next in the module.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

extern float floorf(float value);
extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

/* One corner of a sprite, in the layout of the display lists. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00: two halves, in texels */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} SpriteVertex;

/* The same with the screen center and the depth column, for the systems that write their sprites themselves. */
#define LOAD_FULL_VIEW(view) \
    centerX = (view)->front.x; \
    centerY = (view)->front.y; \
    centerZ = (view)->front.z; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m02 = (view)->m[0][2]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m12 = (view)->m[1][2]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m22 = (view)->m[2][2]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m32 = (view)->m[3][2]; \
    m33 = (view)->m[3][3]


static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* rand() goes up to 2^31. */

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

typedef struct GENPAR_SnowConfig {
    char pad_00[0x4];
    float minSize;                          /* 0x04 */
    char pad_08[0xC];
    float minSpeed;                         /* 0x14 */
    char pad_18[0x4];
    float minPitch;                         /* 0x1C */
    char pad_20[0x4];
    float lift;                             /* 0x24 */
    float decay;                            /* 0x28 */
    float sizeScale;                        /* 0x2C */
    float speedScale;                       /* 0x30 */
    float pitchScale;                       /* 0x34 */
} GENPAR_SnowConfig;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                             /* 0x00 */
    VEC3 sideB;                             /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    VEC3 center;                            /* 0x24 */
} GENPAR_RectangleVolume;

typedef struct SnowParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_SnowConfig *config;        /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float cosYaw;                           /* 0x20 */
    float sinYaw;                           /* 0x24 */
    float cosPitch;                         /* 0x28 */
    float sinPitch;                         /* 0x2C */
} SnowParticle;

void GENPAR_SnowEmit__FiPC17GENPAR_SnowConfigPC22GENPAR_RectangleVolumePC4VEC3iff(int system, const GENPAR_SnowConfig *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float sideAX = volume->sideA.x;
    float sideAY = volume->sideA.y;
    float sideAZ = volume->sideA.z;
    float sideBX = volume->sideB.x;
    float sideBY = volume->sideB.y;
    float sideBZ = volume->sideB.z;
    float normalX = volume->normal.x;
    float normalY = volume->normal.y;
    float normalZ = volume->normal.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        SnowParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        SnowParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, size, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float posX, posY, posZ, velX, velY, velZ, speed;
            float sideU, sideV;

            random = (float)rand();
            size = minSize + sizeScale * random;
            age = 1.0f - start;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = centerX + velX * age;
            posY = centerY + velY * age;
            posZ = centerZ + velZ * age;
            velY += config->lift * age;
            random = (float)rand();
            sideU = random * 9.313226e-10f + -1.0f;
            posX += sideAX * sideU;
            posY += sideAY * sideU;
            posZ += sideAZ * sideU;
            random = (float)rand();
            sideV = random * 9.313226e-10f + -1.0f;
            posX += sideBX * sideV;
            posY += sideBY * sideV;
            posZ += sideBZ * sideV;
            random = (float)rand();
            speed = minSpeed + speedScale * random;
            velX += normalX * speed;
            velY += normalY * speed;
            velZ += normalZ * speed;
            random = (float)rand();
            yaw = random * 2.9258362e-09f + -3.1415927f;
            random = (float)rand();
            pitch = minPitch + pitchScale * random;
            random = (float)rand();
            pitch *= 1.0f - 2.0f * floorf(random * 4.656613e-10f + 0.5f);
            cosYaw = cosf(yaw);
            sinYaw = SinFromCos(yaw, cosYaw);
            cosPitch = cosf(pitch);
            sinPitch = SinFromCos(pitch, cosPitch);
            p->cosYaw = cosYaw * size;
            p->sinYaw = sinYaw * size;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
            p->life = 1.0f - age * config->decay;
            p->config = config;
            start += timeStep;
        }
        wanted -= count;
    }
}

/* A flake; the ones that leave the screen are removed. */
/* The mirror images of a sprite. */
typedef enum FlakeMirror { FLAKE_PLAIN, FLAKE_FLIPPED_Y, FLAKE_FLIPPED_BOTH, FLAKE_FLIPPED_X } FlakeMirror;

typedef struct FlakeConfig {
    char pad_00[0xC];
    float size;                             /* 0x0C */
    unsigned int color;                     /* 0x10 */
    char pad_14[0x8];
    float gravity;                          /* 0x1C */
    char pad_20[0x8];
    float decay;                            /* 0x28 */
} FlakeConfig;

typedef struct FlakeParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const FlakeConfig *config;              /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float scale;                            /* 0x20 */
    unsigned int firstTexel;                /* 0x24: two halves, in texels */
    unsigned int lastTexel;                 /* 0x28 */
    unsigned char mirror;                   /* 0x2C */
} FlakeParticle;

static __inline__ unsigned int TexelU(unsigned int texel)
{
    return texel & 0xFFFF;
}

static __inline__ unsigned int TexelV(unsigned int texel)
{
    return (texel >> 16) & 0xFFFF;
}

static __inline__ void SetFirstCard(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    v->uv = uv;
    v->x = x;
    v->y = y;
    v->z = z;
    v->color = color;
}

static __inline__ void SetLastCard(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    do {
        v->uv = uv;
        v->x = x;
        v->y = y;
        v->z = z;
        v->color = color;
    } while (0);
}

static __inline__ void SetCard(SpriteVertex *v, unsigned int color, unsigned int firstUv, int x0, int y0, unsigned int lastUv, int x1, int y1, int z)
{
    do {
        SetFirstCard(&v[0], firstUv, color, x0, y0, z);
        SetLastCard(&v[1], lastUv, color, x1, y1, z);
    } while (0);
}

static int func_L08_0E5118(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    view = context->render;
    LOAD_FULL_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        FlakeParticle *p = (FlakeParticle *)node->data + node->first;
        FlakeParticle *end = p + node->count;

        do {
            const FlakeConfig *config = p->config;
            float life = p->life - config->decay;
            float velX, velY, velZ, px, py, pz, half;
            int x0, y0, x1, y1, depth;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            velX = p->velocity.x;
            velY = p->velocity.y + config->gravity;
            velZ = p->velocity.z;
            p->velocity.y = velY;
            px = p->pos.x + velX;
            py = p->pos.y + velY;
            pz = p->pos.z + velZ;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            half = config->size;
            half *= p->scale;
            do {
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inv, scaled, relX, relY, relZ, screenX, screenY, halfW, halfH, nearX, nearY;

                if (w < 0.1f)
                    goto hidden;
                inv = 1.0f / w;
                scaled = half * inv;
                relX = x * inv;
                relY = y * inv;
                relZ = z * inv;
                halfW = scaleX * scaled;
                halfH = scaleY * scaled;
                screenX = centerX + relX;
                screenY = centerY + relY;
                x0 = (int)(screenX - halfW);
                y0 = (int)(screenY - halfH);
                x1 = (int)(screenX + halfW);
                y1 = (int)(screenY + halfH);
                depth = (int)(centerZ + relZ);
                nearX = fabsf(relX) - halfW;
                nearY = fabsf(relY) - halfH;
                if (limitX < nearX || limitY < nearY)
                    goto hidden;
            } while (0);
            {
                unsigned int color = config->color;
                unsigned int firstTexel = p->firstTexel;
                unsigned int lastTexel = p->lastTexel;

                if (p->mirror == FLAKE_PLAIN) {
                    SetCard(vertices, color, firstTexel, x0, y0, lastTexel, x1, y1, depth);
                } else if (p->mirror == FLAKE_FLIPPED_Y) {
                    SetCard(vertices, color, firstTexel, x0, y1, lastTexel, x1, y0, depth);
                } else if (p->mirror == FLAKE_FLIPPED_BOTH) {
                    SetCard(vertices, color, firstTexel, x1, y1, lastTexel, x0, y0, depth);
                } else {
                    SetCard(vertices, color, firstTexel, x1, y0, lastTexel, x0, y1, depth);
                }
                pos.x = px;
                pos.y = py;
                pos.z = pz;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    half, half, color, 0, (float)TexelU(firstTexel) / (float)context->width, (float)TexelU(lastTexel) / (float)context->width,
                    (float)TexelV(firstTexel) / (float)context->height, (float)TexelV(lastTexel) / (float)context->height);
            }
            p++;
            continue;
hidden:
            *p = *--end;
        } while (p != end);
        node->count = end - ((FlakeParticle *)node->data + node->first);
    }
    return 0;
}
