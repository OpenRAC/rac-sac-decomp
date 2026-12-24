/* FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi -- 3468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the cards of a flare cluster as rotated 2D cards. Each card is moved a little
 * more along the view direction than the previous one, and the hidden ones are skipped.
 * The second function writes the particles of the system declared next in the module as
 * vertices of one strip: cards that move along one common direction, stay upright along it
 * on the screen and fade when they are seen end on.
 * Adapted from rac-sac-decomp src/levels/shared/SimpleSpark_Spawn__FPC4VEC4T0PC18SimpleSpark_Paramsb_L05.c.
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

/* One vertex of a flare. */
typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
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

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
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

extern VEC3 D_L11_00285FB0;
extern float sqrtf(float x);
extern MATRIX4 g_cam_worldMat;
extern float fabsf(float x);
extern unsigned int TEXMGR_GetWidth__FUi(unsigned int texture);
extern unsigned int TEXMGR_GetHeight__FUi(unsigned int texture);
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

typedef struct DriftConfig {
    char pad_00[0x20];
    float fadeRate;                         /* 0x20 */
    float speed;                            /* 0x24 */
    float alpha;                            /* 0x28 */
} DriftConfig;

typedef struct DriftParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    unsigned int color;                     /* 0x10 */
    float width;                            /* 0x14 */
    float height;                           /* 0x18 */
    const DriftConfig *config;               /* 0x1C */
} DriftParticle;

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

static __inline__ float InverseSqrt(float square)
{
    return 1.0f / sqrtf(square);
}

/* Writes one corner of a card. */
#define PUT_VERTEX(target, texel, tint, left, top, depth) \
    do { \
        DRAW_VertexUVColorPos *out = (target); \
        out->uv = (texel); \
        out->color = (tint); \
        out->x = (left); \
        out->y = (top); \
        out->z = (depth); \
    } while (0)

/* Writes a card as a strip of six vertices: the first corner and the last one are doubled.
   The corners are x0, y0 to x3, y3. */
#define PUT_CARD(strip, uv1, uv2, uv3, tint, depth) \
    do { \
        PUT_VERTEX(&(strip)[0], 0, tint, x0, y0, depth); \
        PUT_VERTEX(&(strip)[1], 0, tint, x0, y0, depth); \
        PUT_VERTEX(&(strip)[2], uv1, tint, x1, y1, depth); \
        PUT_VERTEX(&(strip)[3], uv2, tint, x2, y2, depth); \
        PUT_VERTEX(&(strip)[4], uv3, tint, x3, y3, depth); \
        PUT_VERTEX(&(strip)[5], uv3, tint, x3, y3, depth); \
    } while (0)

static int func_L11_156350(DRAW_VertexUVColorPos *vertices, int capacity, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    DRAW_VertexUVColorPos *vertex = vertices;
    DRAW_VertexUVColorPos *limit = vertices + capacity;
    unsigned int right = context->width;
    unsigned int bottom = context->height << 16;
    unsigned int corner = right | bottom;
    float driftX = D_L11_00285FB0.x;
    float driftY = D_L11_00285FB0.y;
    float driftZ = D_L11_00285FB0.z;
    float v00 = context->render->view[0][0];
    float v01 = context->render->view[0][1];
    float v02 = context->render->view[0][2];
    float v10 = context->render->view[1][0];
    float v11 = context->render->view[1][1];
    float v12 = context->render->view[1][2];
    float v20 = context->render->view[2][0];
    float v21 = context->render->view[2][1];
    float v22 = context->render->view[2][2];
    float eyeX = context->render->view[3][0];
    float eyeY = context->render->view[3][1];
    float eyeZ = context->render->view[3][2];
    float driftSquare = driftX * driftX + driftY * driftY + driftZ * driftZ;
    float driftScale, plane;
    float centerX, centerY, depthScale;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    const DRAW_RenderContext *render;
    PAR_Group *node;

    if (driftSquare < 0.001f * 0.001f) {
        driftScale = 0.0f;
    } else {
        driftScale = 1.0f / driftSquare;
    }
    plane = eyeX * v20 + eyeY * v21 + eyeZ * v22;
    render = context->render;
    centerX = render->front.x;
    centerY = render->front.y;
    depthScale = render->front.z;
    limitX = render->limitX;
    limitY = render->limitY;
    scaleX = render->scaleX;
    scaleY = render->scaleY;
    m00 = render->m[0][0];
    m01 = render->m[0][1];
    m02 = render->m[0][2];
    m03 = render->m[0][3];
    m10 = render->m[1][0];
    m11 = render->m[1][1];
    m12 = render->m[1][2];
    m13 = render->m[1][3];
    m20 = render->m[2][0];
    m21 = render->m[2][1];
    m22 = render->m[2][2];
    m23 = render->m[2][3];
    m30 = render->m[3][0];
    m31 = render->m[3][1];
    m32 = render->m[3][2];
    m33 = render->m[3][3];
    for (node = group->next; node != group; node = node->next) {
        DriftParticle *first, *end, *p;

        if (limit - vertex < node->count * 6) {
            node->count = (limit - vertex) / 6;
            if (node->count == 0) {
                continue;
            }
        }
        first = (DriftParticle *)node->data + node->first;
        end = first + node->count;
        p = first;
        do {
            const DriftConfig *config = p->config;
            float life = p->life;
            float height = p->height;
            float px = p->pos.x + driftX * config->speed;
            float py = p->pos.y + driftY * config->speed;
            float pz = p->pos.z + driftZ * config->speed;
            float width, dx, dy, dz, sideX, sideY, sideZ, square, fade, scale, cosA, sinA;
            float posX, posY, x, y, z, w, inv, halfW, halfH;
            float cosX, sinX, sinY, cosY, extentX, extentY;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            if (px * v20 + py * v21 + pz * v22 - plane < 0.0f || life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life - 1.0f;
            SetVec3(&p->pos, px, py, pz);
            dx = px - eyeX;
            dy = py - eyeY;
            dz = pz - eyeZ;
            sideX = dy * driftZ - dz * driftY;
            sideY = dz * driftX - dx * driftZ;
            sideZ = dx * driftY - dy * driftX;
            square = sideX * sideX + sideY * sideY + sideZ * sideZ;
            fade = config->fadeRate * square * driftScale;
            if (fade <= 0.0f) {
                goto next;
            }
            scale = InverseSqrt(square);
            width = p->width;
            cosA = scale * (sideX * v00 + sideY * v01 + sideZ * v02);
            sinA = scale * (sideX * v10 + sideY * v11 + sideZ * v12);
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                z = px * m02 + py * m12 + pz * m22 + m32;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                halfW = width * inv;
                halfH = height * inv;
                posX = centerX + x * inv;
                posY = centerY + y * inv;
                cosX = cosA * (scaleX * halfW);
                sinX = sinA * (scaleX * halfH);
                sinY = sinA * (scaleY * halfW);
                cosY = cosA * (scaleY * halfH);
                extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                depth = (int)(depthScale + z * inv);
                x0 = (int)(posX - cosX - sinX);
                y0 = (int)(posY - sinY + cosY);
                x1 = (int)(posX - cosX + sinX);
                y1 = (int)(posY - sinY - cosY);
                x2 = (int)(posX + cosX - sinX);
                y2 = (int)(posY + sinY + cosY);
                x3 = (int)(posX + cosX + sinX);
                y3 = (int)(posY + sinY - cosY);
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            /* The corners are counted from the middle of the screen. */
            x0 += 240;
            x1 += 240;
            x2 += 240;
            x3 += 240;
            y0 += 136;
            y1 += 136;
            y2 += 136;
            y3 += 136;
            color = p->color | ((int)(config->alpha * MinFloat(1.0f, fade)) << 24);
            PUT_CARD(vertex, bottom, right, corner, color, depth);
            vertex += 6;
        next:
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (DriftParticle *)node->data;
    }
    return vertex - vertices;
}
