/* FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi -- 2716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the cards of a flare cluster as rotated 2D cards. Each card is moved a little
 * more along the view direction than the previous one, and the hidden ones are skipped.
 * The second function ages the particles of a group, moves them a little towards the camera
 * and draws them as sprites projected on the screen.
 * Adapted from rac-sac-decomp src/levels/27_qwarkdam/EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3_L27.c.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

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

/* One vertex of a flare. */
typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    unsigned int pos[2];                    /* 0x08 */
} DRAW_VertexUVColorPos;

/* The state of one card of a flare. */
typedef struct FLARE_Card {
    float cosA, sinA;                       /* 0x00 */
    float size;                             /* 0x08 */
    float unk_0C;                           /* 0x0C */
} FLARE_Card;

typedef struct FLARE_Cluster {
    float size;                             /* 0x00 */
    char pad_04[0xC];
    FLARE_Card cards[1];                    /* 0x10 */
} FLARE_Cluster;

typedef struct FLARE_CardConfig {
    char pad_00[0x18];
    float size;                             /* 0x18 */
    unsigned int uv0;                       /* 0x1C */
    char pad_20[8];
    unsigned int uv1;                       /* 0x28 */
    unsigned int color;                     /* 0x2C */
    char pad_30[0x10];
} FLARE_CardConfig;

typedef struct FLARE_ClusterConfig {
    float size;                             /* 0x00 */
    float spacing;                          /* 0x04 */
    char pad_08[0x10];
    FLARE_CardConfig cards[1];              /* 0x18 */
} FLARE_ClusterConfig;

extern MATRIX4 g_cam_worldMat;
extern float fabsf(float x);
extern unsigned int TEXMGR_GetWidth__FUi(unsigned int texture);
extern unsigned int TEXMGR_GetHeight__FUi(unsigned int texture);
extern float sqrtf(float x);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

/* The view values that the card loops keep in local variables. */
#define LOAD_VIEW(view) \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m33 = (view)->m[3][3]

/* Projects a rotated card on the screen; jumps to the label when the card is behind the camera or off the screen.
   The extents are the cosine and the sine of the card times its proportions. */
#define SKIP_HIDDEN_CARD(px, py, pz, cosX, sinX, sinY, cosY, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, halfW, halfH, nearX, nearY, sinH, cosH; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        nearX = fabsf(screenX) - fabsf(cosX * halfW) - fabsf(sinX * halfW); \
        sinH = sinY * halfH; \
        cosH = cosY * halfH; \
        nearY = fabsf(screenY) - fabsf(sinH) - fabsf(cosH); \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

/* The fields of a material number. */
typedef struct DRAW_MaterialBits {
    unsigned int unk_00 : 20;
    unsigned int texture : 12;
} DRAW_MaterialBits;

DRAW_VertexUVColorPos *FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(DRAW_VertexUVColorPos *vertices, const FLARE_Cluster *cluster, const FLARE_ClusterConfig *config, int cards, float size, float stretchX, float stretchY, const VEC3 *pos, int depth, const DRAW_RenderContext *render, unsigned int material)
{
    const DRAW_MaterialBits *bits = (const DRAW_MaterialBits *)&material;
    const MATRIX4 *camera = &g_cam_worldMat;
    float clusterSize = size * (config->size + cluster->size);
    float spacing = -clusterSize * config->spacing;
    float stepX = spacing * camera->m[2][0];
    float stepY = spacing * camera->m[2][1];
    float stepZ = spacing * camera->m[2][2];
    const FLARE_Card *card = cluster->cards;
    const FLARE_Card *end = card + cards;
    const FLARE_CardConfig *cardConfig = config->cards;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    float posX, posY, posZ;

    LOAD_VIEW(render);
    posX = pos->x;
    posY = pos->y;
    posZ = pos->z;
    do {
        float cosA = card->cosA;
        float sinA = card->sinA;
        float half = clusterSize * (cardConfig->size + card->size);
        float cosX = cosA * stretchX;
        float sinY = sinA * stretchY;
        float sinX = sinA * stretchX;
        float cosY = cosA * stretchY;

        SKIP_HIDDEN_CARD(posX, posY, posZ, cosX, sinX, sinY, cosY, half, next);
        {
            VEC3 center;
            unsigned int uv0 = cardConfig->uv0;
            unsigned int uv1 = cardConfig->uv1;
            unsigned int color = cardConfig->color;

            center.x = posX;
            center.y = posY;
            center.z = posZ;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &center, material, half, half, color, cosA, sinA, 0,
                (float)(uv0 & 0xFFFF) / (float)TEXMGR_GetWidth__FUi(bits->texture),
                (float)(uv1 & 0xFFFF) / (float)TEXMGR_GetWidth__FUi(bits->texture),
                (float)((uv0 >> 16) & 0xFFFF) / (float)TEXMGR_GetHeight__FUi(bits->texture),
                (float)((uv1 >> 16) & 0xFFFF) / (float)TEXMGR_GetHeight__FUi(bits->texture));
        }
    next:
        posX += stepX;
        posY += stepY;
        posZ += stepZ;
        card++;
        cardConfig++;
    } while (card != end);
    return vertices;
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
