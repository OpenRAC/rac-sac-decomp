/* GCSPAR_EnemyBoltUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the enemy bolts of a giant battle. Each bolt leaves a trail of square cards
 * placed at regular times along its straight path; a card shrinks, changes colour and
 * fades with its age. A bolt whose cards no longer fit in the vertex buffer ends the
 * drawing of its block, and the count of the block is updated.
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/15_giant_clank_metalis/LEVEL_15_123550.c.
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

/* How a bolt trail looks: its cards, their spacing and the colour ramp. */
typedef struct EnemyBoltConfig {
    int field_00;                           /* 0x00 */
    float size;                             /* 0x04 */
    char pad_08[0x10];
    int count;                              /* 0x18 */
    char pad_1C[0x18];
    float fadeRate;                         /* 0x34 */
    float spacing;                          /* 0x38 */
    float density;                          /* 0x3C */
    float aging;                            /* 0x40 */
    float red, redRate;                     /* 0x44 */
    float green, greenRate;                 /* 0x4C */
    float blue, blueRate;                   /* 0x54 */
} EnemyBoltConfig;

typedef struct EnemyBolt {
    float time;                             /* 0x00 */
    float start;                            /* 0x04 */
    VEC3 origin;                            /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    const EnemyBoltConfig *config;          /* 0x20 */
} EnemyBolt;

extern float floorf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);

extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos,
    unsigned int material, float halfW, float halfH, unsigned int color, int index, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

/* Draws a square card with the whole texture of a particle system. */
static __inline__ void DrawCard(float x, float y, float z, float size, unsigned int color, const PAR_Group *group)
{
    VEC3 pos;
    float first = 0.0f;                     /* the edges of the texture */
    float last = 1.0f;

    SetVec3(&pos, x, y, z);
    DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system), size, size, color, 0, first, last, first, last);
}

static __inline__ unsigned int PackColor(int red, int green, int blue, int alpha)
{
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

int GCSPAR_EnemyBoltUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    int room = maxVertices / 2;
    const DRAW_RenderContext *render = context->render;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00 = render->m[0][0];
    float m01 = render->m[0][1];
    float m03 = render->m[0][3];
    float m10 = render->m[1][0];
    float m11 = render->m[1][1];
    float m13 = render->m[1][3];
    float m20 = render->m[2][0];
    float m21 = render->m[2][1];
    float m23 = render->m[2][3];
    float m30 = render->m[3][0];
    float m31 = render->m[3][1];
    float m33 = render->m[3][3];
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        EnemyBolt *p = (EnemyBolt *)block->data + block->first;
        EnemyBolt *last = p + block->count;

        do {
            const EnemyBoltConfig *config = p->config;
            float time = p->time;
            float fade = MinFloat(config->fadeRate * time, 1.0f);
            float scale = fade * config->size;
            int count = config->count;
            float aging, size, sizeRate, redRate, greenRate, blueRate, red, green, blue;
            float redStart, greenStart, blueStart;
            float phase, whole, step, start, alpha, now, nowAlpha, next, nextAlpha;
            float velocityX, velocityY, velocityZ, originX, originY, originZ;

            if (room < count) {
                last = p;
                break;
            }
            room -= count;
            aging = config->aging;
            size = scale * (1.0f + time * aging);
            sizeRate = scale * aging;
            step = config->spacing;
            start = p->start;
            phase = time * config->density;
            redStart = config->red;
            redRate = config->redRate * aging;
            red = redStart + redRate * time;
            greenStart = config->green;
            greenRate = config->greenRate * aging;
            green = greenStart + greenRate * time;
            blueStart = config->blue;
            blueRate = config->blueRate * aging;
            blue = blueStart + blueRate * time;
            whole = floorf(phase) + 1.0f;
            velocityX = p->velocity.x;
            velocityY = p->velocity.y;
            velocityZ = p->velocity.z;
            originX = p->origin.x;
            originY = p->origin.y;
            originZ = p->origin.z;
            alpha = fade * 255.9f;
            now = time;
            nowAlpha = alpha;
            next = whole * step;
            nextAlpha = (whole - phase) * alpha;
            for (;;) {
                if (!(now < start)) {
                    unsigned int color;
                    float x, y, z, width;

                    if (now > 1.0f)
                        break;
                    x = originX + velocityX * now;
                    y = originY + velocityY * now;
                    z = originZ + velocityZ * now;
                    width = size - sizeRate * now;
                    color = PackColor((int)(red - redRate * now), (int)(green - greenRate * now), (int)(blue - blueRate * now), (int)nowAlpha);
                    /* Skip the card when it is behind the camera or completely off screen. */
                    do {
                        float sx = x * m00 + y * m10 + z * m20 + m30;
                        float sy = x * m01 + y * m11 + z * m21 + m31;
                        float w = x * m03 + y * m13 + z * m23 + m33;
                        float inv, screenX, screenY, extent;

                        if (w < 0.1f) goto skip;
                        inv = 1.0f / w;
                        screenX = sx * inv;
                        screenY = sy * inv;
                        extent = width * inv;
                        screenX = fabsf(screenX);
                        screenY = fabsf(screenY);
                        screenX -= scaleX * extent;
                        screenY -= scaleY * extent;
                        if (limitX < screenX || limitY < screenY) goto skip;
                    } while (0);
                    DrawCard(x, y, z, width, color, group);
                }
            skip:
                if (--count == 0)
                    break;
                now = next;
                nowAlpha = nextAlpha;
                nextAlpha = alpha;
                next = now + step;
            }
            p++;
        } while (p != last);
        block->count = last - ((EnemyBolt *)block->data + block->first);
    }
    return 0;
}
