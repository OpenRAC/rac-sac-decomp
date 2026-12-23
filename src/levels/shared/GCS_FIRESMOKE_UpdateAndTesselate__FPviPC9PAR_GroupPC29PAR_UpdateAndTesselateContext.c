/* GCS_FIRESMOKE_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 2116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the fire and smoke puffs of a giant battle for one frame and draws each one
 * that is on the screen as two cards, the fire and the smoke. The puffs drift with
 * the scrolling of the battle; the dead ones are removed from their block.
 * Adapted from rac-sac-decomp src/levels/shared/FIRESMOKE_EmitParticlesInCylinder__FiPC25FIRESMOKE_CylinderEmitteriff.c.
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

/* How the puffs move, grow and fade. */
typedef struct FireSmokeMotion {
    float lift;                             /* 0x00 */
    float drag;                             /* 0x04 */
    float fireStart;                        /* 0x08 */
    float fireEnd;                          /* 0x0C */
    float smokeStart;                       /* 0x10 */
    float smokeEnd;                         /* 0x14 */
    float fadeRate;                         /* 0x18 */
    float driftGain;                        /* 0x1C */
    float drift;                            /* 0x20 */
} FireSmokeMotion;

typedef struct FireSmoke {
    float age;                              /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int color;                     /* 0x24 */
    float glow;                             /* 0x28 */
    float smoke;                            /* 0x2C */
    unsigned int uv;                        /* 0x30 */
    const FireSmokeMotion *motion;          /* 0x34 */
} FireSmoke;

/* One vertex of the buffer that the particles are drawn to. */
typedef struct PAR_Vertex {
    float field_00[4];                      /* 0x00 */
} PAR_Vertex;

/* The state of the giant battle; only its scrolling speed is used here. */
typedef struct GiantBattle {
    char pad_00[0x44060];
    VEC3 scroll;                            /* 0x44060 */
} GiantBattle;

extern GiantBattle g_gcs;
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
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* The bits of a packed texture corner that lie inside the texture or on its far edge. */
static __inline__ unsigned int PackMask(unsigned int width, unsigned int height)
{
    unsigned int mask = width;

    mask |= width >> 1;
    mask |= height << 16;
    mask |= height << 15;
    return mask;
}

/* A grey colour with its opacity. */
static __inline__ unsigned int PackGray(int shade, int alpha)
{
    unsigned int color = alpha << 24;

    color |= shade << 16;
    color |= shade << 8;
    color |= shade;
    return color;
}

/* The two halves of a packed texture corner, as a fraction of the texture. */
#define CORNER_U(uv, context) ((float)((uv) & 0xFFFF) / (float)(context)->width)
#define CORNER_V(uv, context) ((float)(((uv) >> 16) & 0xFFFF) / (float)(context)->height)

void *GCS_FIRESMOKE_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int maxVertices,
    PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    PAR_Vertex *vertices = (PAR_Vertex *)data;
    PAR_Vertex *end = vertices + maxVertices;
    float scrollX = g_gcs.scroll.x;
    float scrollY = g_gcs.scroll.y;
    float scrollZ = g_gcs.scroll.z;
    const DRAW_RenderContext *render = context->render;
    unsigned int width = context->width;
    unsigned int height = context->height;
    unsigned int mask = PackMask(width, height);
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
        unsigned int space = end - vertices;
        unsigned int room = space / 4;
        FireSmoke *p;
        FireSmoke *last;

        /* Each puff needs room for four vertices. */
        if (space < block->count * 4) {
            block->count = room;
            if (block->count == 0) {
                continue;
            }
        }
        p = (FireSmoke *)block->data + block->first;
        last = p + block->count;
        do {
            float age = p->age + 1.0f;
            float life = 1.0f - age * p->rate;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const FireSmokeMotion *motion;
                float drift, velX, velY, velZ, x, y, z, fireSize, smokeSize, fade, alpha;
                unsigned int uv, uv0, uv1, uv2, uv3, fireColor, smokeColor;
                int shade;
                VEC3 pos;

                p->age = age;
                motion = p->motion;
                drift = motion->drift + motion->driftGain * (1.0f - life);
                velX = motion->drag * p->vel.x;
                velY = motion->drag * p->vel.y + motion->lift;
                velZ = motion->drag * p->vel.z;
                x = p->pos.x + velX + scrollX * drift;
                y = p->pos.y + velY + scrollY * drift;
                z = p->pos.z + velZ + scrollZ * drift;
                SetVec3(&p->vel, velX, velY, velZ);
                SetVec3(&p->pos, x, y, z);
                fireSize = p->size * (motion->fireEnd + (motion->fireStart - motion->fireEnd) * life);
                smokeSize = p->size * (motion->smokeEnd + (motion->smokeStart - motion->smokeEnd) * life);
                /* Skip the puff when it is behind the camera or completely off screen. */
                do {
                    float screenX = x * m00 + y * m10 + z * m20 + m30;
                    float screenY = x * m01 + y * m11 + z * m21 + m31;
                    float w = x * m03 + y * m13 + z * m23 + m33;
                    float inv, cardX, cardY, fireExtent, smokeExtent, fireX, fireY, smokeX, smokeY;

                    if (w < 0.1f) {
                        goto next;
                    }
                    inv = 1.0f / w;
                    cardX = fabsf(screenX * inv);
                    cardY = fabsf(screenY * inv);
                    fireExtent = fireSize * inv;
                    smokeExtent = smokeSize * inv;
                    fireX = cardX - scaleX * fireExtent;
                    fireY = cardY - scaleY * fireExtent;
                    smokeX = cardX - scaleX * smokeExtent;
                    smokeY = cardY - scaleY * smokeExtent;
                    if (limitX < fireX || limitY < fireY || limitX < smokeX || limitY < smokeY) {
                        goto next;
                    }
                } while (0);
                fade = MinFloat(1.0f, life * motion->fadeRate);
                uv = p->uv;
                uv0 = uv & mask;
                uv1 = (uv >> 2) & mask;
                uv2 = (uv >> 4) & mask;
                uv3 = (uv >> 6) & mask;
                alpha = life * 255.9f * life;
                shade = (int)(p->glow + life * p->smoke);
                fireColor = p->color | ((int)alpha << 24);
                smokeColor = PackGray(shade, (int)((255.9f - alpha) * fade));
                SetVec3(&pos, x, y, z);
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    fireSize, fireSize, fireColor, 0,
                    CORNER_U(uv0, context), CORNER_U(uv1, context), CORNER_V(uv0, context), CORNER_V(uv1, context));
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    smokeSize, smokeSize, smokeColor, 0,
                    CORNER_U(uv2, context), CORNER_U(uv3, context), CORNER_V(uv2, context), CORNER_V(uv3, context));
next:
                p++;
            }
        } while (p != last);
        block->count = last - ((FireSmoke *)block->data + block->first);
    }
    return 0;
}
