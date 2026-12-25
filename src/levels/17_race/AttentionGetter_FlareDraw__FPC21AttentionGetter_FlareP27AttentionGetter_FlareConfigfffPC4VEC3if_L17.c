/* AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if -- 1680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the lens flare of an attention getter. The flare is moved along the line of sight, by
 * the given distance, so that the object it belongs to does not hide it. The second function
 * updates the glow sprites of a particle group: they fade in, then out, while they spin around
 * their own center, and each one is drawn as a rotated card. The size of a card starts at 1, a
 * value that every path replaces before the card is drawn. A particle that ends its first phase
 * has its time stored twice, the second time as zero.
 *
 * Adapted from rac-sac-decomp src/levels/shared/AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if_L01.c.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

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

typedef struct AttentionGetter_Flare AttentionGetter_Flare;

/* One vertex of a flare. */
typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    unsigned int pos[2];                    /* 0x08 */
} DRAW_VertexUVColorPos;

typedef struct FLARE_ClusterConfig {
    float baseSize;                         /* 0x00 */
} FLARE_ClusterConfig;

typedef struct AttentionGetter_FlareConfig {
    unsigned int texture;                   /* 0x00 */
    unsigned int material;                  /* 0x04 */
    FLARE_ClusterConfig cluster;            /* 0x08 */
} AttentionGetter_FlareConfig;

extern float sqrtf(float x);
extern MATRIX4 g_cam_worldMat;
extern DRAW_VertexUVColorPos *FLARE_Draw2DBegin__Fii(int clusters, int cards);
extern void FLARE_Draw2DEnd__FiUi(int count, unsigned int material);
extern int DRAW_IsMaterialLorez__FUi(unsigned int material);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int lorez);
extern DRAW_VertexUVColorPos *FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(DRAW_VertexUVColorPos *vertices, const AttentionGetter_Flare *cluster, const FLARE_ClusterConfig *config, int cards, float size, float cosA, float sinA, const VEC3 *pos, int depth, const DRAW_RenderContext *render, unsigned int material);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return &g_cam_worldMat;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void MoveAlong(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = a->x + b->x * scale;
    float y = a->y + b->y * scale;
    float z = a->z + b->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
}

/* The unit vector of a direction, or the fallback when the direction is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 1.0f / 1048576.0f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(lengthSquared);

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

void AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if(const AttentionGetter_Flare *flare, AttentionGetter_FlareConfig *config, float size, float cosA, float sinA, const VEC3 *pos, int depth, float distance)
{
    const MATRIX4 *camera = GetCameraMatrix();
    const VEC3 *front = (const VEC3 *)&camera->row[2];
    VEC3 toFlare;
    VEC3 direction;
    VEC3 center;
    const FLARE_ClusterConfig *cluster;
    unsigned int material;
    DRAW_VertexUVColorPos *vertices;

    Sub(&toFlare, pos, (const VEC3 *)&camera->row[3]);
    NormalizeOr(&direction, &toFlare, front);
    MoveAlong(&center, pos, &direction, distance);
    cluster = &config->cluster;
    material = config->material;
    vertices = FLARE_Draw2DBegin__Fii(1, 2);
    if (vertices) {
        const DRAW_RenderContext *render = DRAW_GetRenderContext__Fb(DRAW_IsMaterialLorez__FUi(material));
        int count = FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(vertices, flare, cluster, 2, size, cosA, sinA, &center, depth, render, material) - vertices;

        if (count) {
            FLARE_Draw2DEnd__FiUi(count, material);
        }
    }
}


typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

typedef struct GlowConfig {
    unsigned int startColor;                /* 0x00 */
    unsigned int fullColor;                 /* 0x04 */
    unsigned int endColor;                  /* 0x08 */
    float startSize;                        /* 0x0C */
    float fullSize;                         /* 0x10 */
    float endSize;                          /* 0x14 */
} GlowConfig;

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
    const GlowConfig *config;               /* 0x24 */
} PAR_Group;

typedef struct GlowParticle {
    VEC3 offset;                            /* 0x00: from the center, for a radius of 1 */
    float time;                             /* 0x0C: from 0 to 1 in each phase */
    float fadeInStep;                       /* 0x10 */
    float fadeOutStep;                      /* 0x14 */
    float startRadius;                      /* 0x18 */
    float cosine;                           /* 0x1C */
    float sine;                             /* 0x20 */
    float stepCosine;                       /* 0x24 */
    float stepSine;                         /* 0x28 */
    unsigned char fadingOut;                /* 0x2C */
} GlowParticle;

extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render,
    const VEC3 *pos, unsigned int material, float halfWidth, float halfHeight, unsigned int color, float cosine,
    float sine, int unused, float u0, float u1, float v0, float v1);

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ unsigned int TexelU(unsigned int texel)
{
    return texel & 0xFFFF;
}

static __inline__ unsigned int TexelV(unsigned int texel)
{
    return (texel >> 16) & 0xFFFF;
}

int func_L17_0E9DE8(DRAW_VertexUVColorPos *vertices, int maxVertices, PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
{
    DRAW_VertexUVColorPos *vertexEnd = vertices + maxVertices;
    unsigned int lastTexel = context->width | (context->height << 16);
    const GlowConfig *config = group->config;
    float centerX = group->center.x;
    float centerY = group->center.y;
    float centerZ = group->center.z;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        GlowParticle *p, *end;
        int room = vertexEnd - vertices;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (GlowParticle *)block->data + block->first;
        end = p + block->count;
        do {
            float x, y, z, sine, cosine;
            float size = 1.0f;
            unsigned int color;
            VEC3 pos;

            if (p->fadingOut) {
                float time = p->time + p->fadeOutStep;

                p->time = time;
                if (time >= 1.0f) {
                    *p = *--end;
                    continue;
                }
                x = p->offset.x * group->radius + centerX;
                y = p->offset.y * group->radius + centerY;
                z = p->offset.z * group->radius + centerZ;
                size = Lerp(config->fullSize, config->endSize, time);
                color = MU_LerpColor__FUiUif(config->fullColor, config->endColor, time);
            } else {
                float time = p->time + p->fadeInStep;

                p->time = time;
                if (time >= 1.0f) {
                    p->time = 0.0f;
                    p->fadingOut = 1;
                    x = p->offset.x * group->radius + centerX;
                    y = p->offset.y * group->radius + centerY;
                    z = p->offset.z * group->radius + centerZ;
                    size = Lerp(config->fullSize, config->endSize, 0.0f);
                    color = MU_LerpColor__FUiUif(config->fullColor, config->endColor, 0.0f);
                } else {
                    float radius = Lerp(p->startRadius, group->radius, time);

                    x = p->offset.x * radius + centerX;
                    y = p->offset.y * radius + centerY;
                    z = p->offset.z * radius + centerZ;
                    size = Lerp(config->startSize, config->fullSize, time);
                    color = MU_LerpColor__FUiUif(config->startColor, config->fullColor, time);
                }
            }
            cosine = p->cosine * p->stepCosine - p->sine * p->stepSine;
            sine = p->sine * p->stepCosine + p->cosine * p->stepSine;
            p->sine = sine;
            p->cosine = cosine;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosine, sine, 0,
                0.0f / (float)context->width, (float)TexelU(lastTexel) / (float)context->width,
                0.0f / (float)context->height, (float)TexelV(lastTexel) / (float)context->height);
            p++;
        } while (p != end);
        block->count = end - ((GlowParticle *)block->data + block->first);
    }
    return 0;
}
