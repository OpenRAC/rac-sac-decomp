/* EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3 -- 1668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Feeds a charge-up effect: picks a random particle radius, blends the number of particles and the size of
 * the glow with the charge amount, moves the group to the emitter and starts the particles.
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
    VEC3 side;                              /* 0x40 */
    char pad_4C[4];
    VEC3 up;                                /* 0x50 */
    char pad_5C[0x14];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    float centerZ;                          /* 0xC8 */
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
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void VEC_CopyTo(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

typedef struct SPRITE_Vertex {
    unsigned short u, v;                    /* 0x00 */
    short x, y, z;                          /* 0x04 */
} SPRITE_Vertex;

typedef struct SPRITE_Config {
    int unused0;
    float size;                             /* 0x04 */
    float towardEye;                        /* 0x08 */
    float rate;                             /* 0x0C */
} SPRITE_Config;

typedef struct SPRITE_Particle {
    float time;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const SPRITE_Config *config;            /* 0x10 */
} SPRITE_Particle;

typedef struct EnergyEmitterConfig {
    float radiusMin;                        /* 0x00 */
    float radiusMax;                        /* 0x04 */
    float sizeStart;                        /* 0x08 */
    float sizeEnd;                          /* 0x0C */
    unsigned int countStart;                /* 0x10 */
    unsigned int countEnd;                  /* 0x14 */
} EnergyEmitterConfig;

typedef struct EnergyChargeGroup {
    char pad_00[0x14];
    VEC3 pos;                               /* 0x14 */
    float size;                             /* 0x20 */
} EnergyChargeGroup;

extern unsigned int fptoui(float x);
extern void EnergyCharge_Emit__FP17EnergyChargeGroupfUi(EnergyChargeGroup *group, float radius, unsigned int count);

/* The larger of two values, by address. */
static __inline__ const float *Larger(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ float Blend(float from, float to, float amount)
{
    return (to - from) * amount + from;
}

void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group,
    const EnergyEmitterConfig *config, float charge, const VEC3 *pos)
{
    float radiusMin = *Larger(&config->sizeStart, &config->radiusMin);
    float radiusRange = *Larger(&config->sizeStart, &config->radiusMax) - radiusMin;
    float radius = radiusMin + radiusRange * (rand() * 4.656613e-10f);
    float count = Blend(config->countStart, config->countEnd, charge);

    VEC_CopyTo(&group->pos, pos);
    group->size = (config->sizeEnd - config->sizeStart) * charge + config->sizeStart;
    // DrawSprites, the renderer that follows, belongs to the same unit.
    EnergyCharge_Emit__FP17EnergyChargeGroupfUi(group, radius, fptoui(count));
}

static __inline__ void SetVertex(SPRITE_Vertex *vertex, unsigned int u, unsigned int v, int x, int y, int z)
{
    do {
        vertex->u = u;
        vertex->v = v;
        vertex->x = x;
        vertex->y = y;
        vertex->z = z;
    } while (0);
}

/* Draws the particles as sprites, moved a little towards the camera and projected here to screen coordinates. */
static int DrawSprites(SPRITE_Vertex *vertices, int maxVertices, PAR_Block *group, PAR_DrawContext *context)
{
    SPRITE_Vertex *last = vertices + maxVertices;
    SPRITE_Vertex *next = vertices;
    ViewInfo *view = context->view;
    unsigned int tilesY = context->tilesY;
    unsigned int tilesX = context->tilesX;
    float eyeX = view->eye.x, eyeY = view->eye.y, eyeZ = view->eye.z;
    float centerX = view->centerX, centerY = view->centerY, centerZ = view->centerZ;
    float limitX = view->limitX, limitY = view->limitY;
    float scaleX = view->scaleX, scaleY = view->scaleY;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        SPRITE_Particle *p;
        SPRITE_Particle *end;

        if (last - next < block->count * 2) {
            block->count = (last - next) / 2;
            if (block->count == 0) {
                continue;
            }
        }
        p = (SPRITE_Particle *)block->parts + block->first;
        end = p + block->count;
        do {
            const SPRITE_Config *config = p->config;
            float time, worldX, worldY, worldZ, eyeDX, eyeDY, eyeDZ, square, pull, size, scale;
            float x, y, z, w, inv, sizeX, sizeY, screenX, screenY, screenZ, extentX, extentY;
            int left, top, right, bottom, depth;

            time = p->time - config->rate;
            if (time < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->time = time;
            worldX = p->pos.x;
            worldY = p->pos.y;
            worldZ = p->pos.z;
            eyeDX = eyeX - worldX;
            eyeDY = eyeY - worldY;
            eyeDZ = eyeZ - worldZ;
            square = eyeDX * eyeDX + eyeDY * eyeDY + eyeDZ * eyeDZ;
            if (square > 9.5367432e-7f) {
                pull = config->towardEye * (1.0f / sqrtf(square));
                worldX += eyeDX * pull;
                worldY += eyeDY * pull;
                worldZ += eyeDZ * pull;
            }
            size = config->size;
            do {
                x = worldX * m00 + worldY * m10 + worldZ * m20 + m30;
                y = worldX * m01 + worldY * m11 + worldZ * m21 + m31;
                z = worldX * m02 + worldY * m12 + worldZ * m22 + m32;
                w = worldX * m03 + worldY * m13 + worldZ * m23 + m33;
                if (w < 0.1f) {
                    goto skip;
                }
                inv = 1.0f / w;
                screenX = x * inv;
                screenY = y * inv;
                screenZ = z * inv;
                scale = size * inv;
                sizeX = scaleX * scale;
                sizeY = scaleY * scale;
                left = (int)(centerX + screenX - sizeX);
                top = (int)(centerY + screenY - sizeY);
                right = (int)(centerX + screenX + sizeX);
                bottom = (int)(centerY + screenY + sizeY);
                depth = (int)(centerZ + screenZ);
                extentX = fabsf(screenX) - sizeX;
                extentY = fabsf(screenY) - sizeY;
                if (extentX > limitX || extentY > limitY) {
                    goto skip;
                }
            } while (0);
            SetVertex(&next[0], 0, 0, left, top, depth);
            SetVertex(&next[1], tilesX, tilesY, right, bottom, depth);
            next += 2;
        skip:
            p++;
        } while (p != end);
        block->count = end - ((SPRITE_Particle *)block->parts + block->first);
    }
    return next - vertices;
}
