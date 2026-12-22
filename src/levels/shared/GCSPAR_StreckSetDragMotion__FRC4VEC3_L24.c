/* GCSPAR_StreckSetDragMotion__FRC4VEC3 -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the motion that drags the particles of Streck. The second routine updates
 * and draws the particles of the system declared next in the module.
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

extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

/* The view values that the particle loops keep in local variables. */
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


/* The same for a card that is not rotated. */
#define SKIP_HIDDEN_FLAT_CARD(px, py, pz, size, hidden) \
    do { \
        float nearW = 0.1f; \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, halfW, halfH, nearX, nearY; \
        if (w < nearW) \
            goto hidden; \
        inv = 1.0f / w; \
        screenX = x * inv; \
        screenY = y * inv; \
        scaled = size * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        nearX = fabsf(screenX) - halfW; \
        nearY = fabsf(screenY) - halfH; \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)


extern VEC3 D_L24_00227718;

void GCSPAR_StreckSetDragMotion__FRC4VEC3(const VEC3 *motion)
{
    D_L24_00227718 = *motion;
}

/* The particle systems that follow in the original file, one per level. */
/* One entry of the card buffer of the caller; nothing is written to it here. */
typedef struct CardSlot {
    char pad_00[0x10];
} CardSlot;

typedef struct PickupConfig {
    char pad_00[0x4];
    float size;                             /* 0x04 */
    char pad_08[0x4];
    float decay;                            /* 0x0C */
    unsigned int color;                     /* 0x10 */
    float alpha;                            /* 0x14 */
} PickupConfig;

typedef struct PickupParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const PickupConfig *config;             /* 0x10 */
} PickupParticle;

static int func_L24_1103C8(CardSlot *cards, int cardCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    CardSlot *cardEnd = cards + cardCount;
    PAR_Group *node;

    view = context->render;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        PickupParticle *p, *end;

        /* Drop the particles whose cards do not fit in the rest of the buffer. */
        if (cardEnd - cards < node->count * 2) {
            node->count = (cardEnd - cards) / 2;
            if (node->count == 0)
                continue;
        }
        p = (PickupParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const PickupConfig *config = p->config;
            float life = p->life - config->decay;
            float px, py, pz;
            float half;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            px = p->pos.x;
            py = p->pos.y;
            pz = p->pos.z;
            half = life * config->size;
            SKIP_HIDDEN_FLAT_CARD(px, py, pz, half, next);
            color = config->color | ((int)(config->alpha * life) << 24);
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
next:
            p++;
        } while (p != end);
        node->count = end - ((PickupParticle *)node->data + node->first);
    }
    return 0;
}
