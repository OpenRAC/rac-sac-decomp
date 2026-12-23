/* FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi -- 2824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the cards of a flare cluster as rotated 2D cards. Each card is moved a little
 * more along the view direction than the previous one, and the hidden ones are skipped.
 * The second function moves, fades and draws the particles of the system declared next in the module.
 * Adapted from rac-sac-decomp src/levels/shared/GENPAR_BoltTrailEmit__FiPC22GENPAR_BoltTrailConfigPC18GENPAR_PointVolumePC4VEC3iff_L01.c.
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
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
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

/* Packs float channels into a color. */
static __inline__ unsigned int PackRGB(float red, float green, float blue)
{
    return ((int)blue << 16) | ((int)green << 8) | (int)red;
}

typedef struct BootFireConfig {
    char pad_00[0x10];
    float size;                             /* 0x10 */
    char pad_14[0x14];
    float drag;                             /* 0x28 */
    char pad_2C[0x8];
    unsigned int opacity;                   /* 0x34 */
    float red, green, blue;                 /* 0x38 */
} BootFireConfig;

typedef struct BootFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const BootFireConfig *config;           /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
    const MATRIX4 *space;                   /* 0x34 */
} BootFireParticle;

static int func_L02_0FA368(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    unsigned int width, height;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    view = context->render;
    width = context->width;
    height = context->height;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        BootFireParticle *p = (BootFireParticle *)node->data + node->first;
        BootFireParticle *end = p + node->count;

        do {
            const BootFireConfig *config = p->config;
            float life = p->life - p->decay;
            float vx, vy, vz, px, py, pz;
            const MATRIX4 *space;
            float wx, wy, wz;
            float c, s, ds, dc, cosA, sinA;
            float half;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            vx = p->velocity.x * config->drag;
            vy = p->velocity.y * config->drag;
            vz = p->velocity.z * config->drag;
            px = p->pos.x + vx;
            py = p->pos.y + vy;
            pz = p->pos.z + vz;
            p->velocity.x = vx;
            p->velocity.z = vz;
            p->velocity.y = vy;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            space = p->space;
            wx = px * space->m[0][0] + py * space->m[1][0] + pz * space->m[2][0] + space->m[3][0];
            wy = px * space->m[0][1] + py * space->m[1][1] + pz * space->m[2][1] + space->m[3][1];
            wz = px * space->m[0][2] + py * space->m[1][2] + pz * space->m[2][2] + space->m[3][2];
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = life * config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(wx, wy, wz, cosA, sinA, sinA, cosA, half, next);
            color = PackRGB(config->red * life, config->green * life, config->blue * life) | config->opacity;
            pos.x = wx;
            pos.y = wy;
            pos.z = wz;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                0.05f, 0.05f, color, cosA, sinA, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                0.0f / (float)context->height, (float)height / (float)context->height);
next:
            p++;
        } while (p != end);
        node->count = end - ((BootFireParticle *)node->data + node->first);
    }
    return 0;
}
