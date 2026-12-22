/* EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3 -- 1728 bytes.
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
extern unsigned int PAR_GetSystemMaterial__Fi(int system);

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float cosine, float sine, int flags,
    float u0, float u1, float v0, float v1);

static __inline__ void VEC_CopyTo(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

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
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float amount);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

typedef struct CARD_Vertex {
    float x, y, z;
    unsigned int color;
} CARD_Vertex;

typedef struct CHARGE_Particle {
    VEC3 pos;                               /* 0x00 */
    const MATRIX4 *parent;           /* 0x0C */
    float velX, velZ;                       /* 0x10 */
    float height, heightRate;               /* 0x18 */
    float width, widthRate;                 /* 0x20 */
    float sine, cosine;                     /* 0x28 */
    unsigned int color0, color1;            /* 0x30 */
    float fade, fadeRate;                   /* 0x38 */
    float velY;                             /* 0x40 */
    float time, rate;                       /* 0x44 */
} CHARGE_Particle;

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
    // DrawChargeCards, the renderer that follows, belongs to the same unit.
    EnergyCharge_Emit__FP17EnergyChargeGroupfUi(group, radius, fptoui(count));
}

static __inline__ float TileU(const PAR_DrawContext *context, unsigned int column)
{
    return (float)column / context->tilesX;
}

static __inline__ float TileV(const PAR_DrawContext *context, unsigned int row)
{
    return (float)row / context->tilesY;
}

/* Turns a direction around the vertical axis, one coordinate after the other. */
static __inline__ void Turn(float *x, float *z, float sine, float cosine)
{
    *x = cosine * *x - sine * *z;
    *z = cosine * *z + sine * *x;
}

/* Draws the particles as cards stretched along their movement; the particles circle around their centre. */
static int DrawChargeCards(CARD_Vertex *vertices, int maxVertices, PAR_Block *group, PAR_DrawContext *context)
{
    CARD_Vertex *last = vertices + maxVertices;
    ViewInfo *view = context->view;
    unsigned int tilesX = context->tilesX;
    unsigned int tilesY = context->tilesY;
    float sideX = view->side.x, sideY = view->side.y, sideZ = view->side.z;
    float upX = view->up.x, upY = view->up.y, upZ = view->up.z;
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        CHARGE_Particle *p;
        CHARGE_Particle *end;

        if (last - vertices < block->count * 6) {
            block->count = (last - vertices) / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (CHARGE_Particle *)block->parts + block->first;
        end = p + block->count;
        do {
            VEC3 pos, dir;
            float turnSine, turnCosine, sine, cosine, length, scale, width, height;
            unsigned int color;

            p->time += p->rate;
            if (p->time > 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            pos.x = p->pos.x + p->velX;
            pos.y = p->pos.y + p->velY;
            pos.z = p->pos.z + p->velZ;
            turnSine = p->sine;
            turnCosine = p->cosine;
            Turn(&pos.x, &pos.z, turnSine, turnCosine);
            Turn(&p->velX, &p->velZ, turnSine, turnCosine);
            dir.x = pos.x - p->pos.x;
            dir.y = pos.y - p->pos.y;
            dir.z = pos.z - p->pos.z;
            VEC_CopyTo(&p->pos, &pos);
            p->fade += p->fadeRate;
            color = MU_LerpColor__FUiUif(p->color0, p->color1, p->fade);
            p->height += p->heightRate;
            p->width += p->widthRate;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, p->parent, &pos);
            VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&dir, p->parent, &dir);
            length = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            scale = 1.0f / length;
            cosine = scale * (dir.x * sideX + dir.y * sideY + dir.z * sideZ);
            sine = scale * (dir.x * upX + dir.y * upY + dir.z * upZ);
            height = p->height * length;
            width = p->width * length;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), width, height, color,
                cosine, sine, 0, TileU(context, 0), TileU(context, tilesX), TileV(context, 0), TileV(context, tilesY));
            p++;
        } while (p != end);
        block->count = end - ((CHARGE_Particle *)block->parts + block->first);
    }
    return 0;
}
