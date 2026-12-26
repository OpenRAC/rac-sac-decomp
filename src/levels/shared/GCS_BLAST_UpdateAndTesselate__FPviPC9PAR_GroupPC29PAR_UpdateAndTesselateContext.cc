/* GCS_BLAST_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the blast particles of the space combat game for one frame and writes one card for each
 * one that is on the screen. The particles drift with the scrolling of the game, grow and fade;
 * the dead ones are removed from their block. The picture of a card is one of the eight ways to
 * turn or mirror the texture.
 *
 * Adapted from src/levels/shared/GCS_FIRESMOKE_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext.c.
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

/* How the particles of a group move and grow. */
typedef struct GCS_BLAST_GroupConfig {
    float lift;                             /* 0x00 */
    float drag;                             /* 0x04 */
    float sizeEnd;                          /* 0x08 */
    float sizeGain;                         /* 0x0C */
    char pad_10[4];
    float driftGain;                        /* 0x14 */
    float drift;                            /* 0x18 */
} GCS_BLAST_GroupConfig;

typedef struct GCS_BLAST_Particle {
    float age;                              /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int color;                     /* 0x24 */
    unsigned char cell;                     /* 0x28 */
    char pad_29[3];
    const GCS_BLAST_GroupConfig *group;     /* 0x2C */
} GCS_BLAST_Particle;

/* One corner of a sprite, in the layout of the display lists. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00: two halves, in texels */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} SpriteVertex;

/* The packed texture corners of a card. */
typedef struct CardCorners {
    unsigned int first;                     /* 0x00 */
    unsigned int last;                      /* 0x04 */
} CardCorners;

/* The eight ways to turn or mirror the texture on a card. */
typedef struct CardTurns {
    CardCorners corners[8];
} CardTurns;

/* The state of the giant battle; only its scrolling speed is used here. */
typedef struct GiantBattle {
    char pad_00[0x44060];
    VEC3 scroll;                            /* 0x44060 */
} GiantBattle;

extern "C" {
extern GiantBattle g_gcs;
extern float fabsf(float x);
}

static inline void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The two corners of a card; the fields are written in another order for each. */
#define PUT_FIRST_CORNER(vert, texel, tint, px, py, pz) \
    do { \
        SpriteVertex *put = (vert); \
        put->uv = (texel); \
        put->x = (px); \
        put->y = (py); \
        put->z = (pz); \
        put->color = (tint); \
    } while (0)

#define PUT_LAST_CORNER(vert, texel, tint, px, py, pz) \
    do { \
        SpriteVertex *put = (vert); \
        put->uv = (texel); \
        put->color = (tint); \
        put->x = (px); \
        put->y = (py); \
        put->z = (pz); \
    } while (0)

#define PUT_CARD(verts, tint, uvA, xA, yA, uvB, xB, yB, depth) \
    do { \
        PUT_FIRST_CORNER(&(verts)[0], uvA, tint, xA, yA, depth); \
        PUT_LAST_CORNER(&(verts)[1], uvB, tint, xB, yB, depth); \
    } while (0)

static inline void MakeTurns(CardTurns *out, unsigned int width, unsigned int halfWidth, unsigned int halfHeight)
{
    CardCorners corners[8] = {
        { 0, halfWidth | halfHeight },
        { halfHeight, halfWidth },
        { halfWidth, halfHeight },
        { halfWidth | halfHeight, 0 },
        { halfWidth, width | halfHeight },
        { halfWidth | halfHeight, width },
        { width, halfWidth | halfHeight },
        { width | halfHeight, halfWidth }
    };

    *out = *(const CardTurns *)corners;
}

extern "C" void *GCS_BLAST_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int maxVertices,
    PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *vertices = (SpriteVertex *)data;
    SpriteVertex *start = (SpriteVertex *)data;
    SpriteVertex *end = start + maxVertices;
    unsigned int width = context->width;
    unsigned int halfWidth = width >> 1;
    unsigned int halfHeight = (unsigned int)context->height << 15;
    CardTurns turns;
    float scrollX;
    float scrollY;
    float scrollZ;
    const DRAW_RenderContext *render;
    float centerX;
    float centerY;
    float centerZ;
    float limitX;
    float limitY;
    float scaleX;
    float scaleY;
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
    PAR_Group *block;

    MakeTurns(&turns, width, halfWidth, halfHeight);
    scrollX = g_gcs.scroll.x;
    scrollY = g_gcs.scroll.y;
    scrollZ = g_gcs.scroll.z;
    render = context->render;
    centerX = render->front.x;
    centerY = render->front.y;
    centerZ = render->front.z;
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

    for (block = group->next; block != group; block = block->next) {
        int space = end - vertices;
        GCS_BLAST_Particle *p;
        GCS_BLAST_Particle *last;

        /* Each particle needs room for two vertices. */
        if (space < block->count * 2) {
            block->count = space / 2;
            if (block->count == 0) {
                continue;
            }
        }
        p = (GCS_BLAST_Particle *)block->data + block->first;
        last = p + block->count;
        do {
            float age = p->age + 1.0f;
            float life = 1.0f - age * p->rate;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const GCS_BLAST_GroupConfig *config;
                float drift, velX, velY, velZ, x, y, z, size, growth;
                int x0, y0, x1, y1, depth;

                p->age = age;
                config = p->group;
                drift = config->drift + config->driftGain * (1.0f - life);
                velX = config->drag * p->vel.x;
                velY = config->drag * p->vel.y + config->lift;
                velZ = config->drag * p->vel.z;
                growth = config->sizeEnd + config->sizeGain * life;
                x = p->pos.x + velX + scrollX * drift;
                y = p->pos.y + velY + scrollY * drift;
                z = p->pos.z + velZ + scrollZ * drift;
                SetVec3(&p->vel, velX, velY, velZ);
                SetVec3(&p->pos, x, y, z);
                size = p->size * growth;
                /* Skip the particle when it is behind the camera or completely off screen. */
                do {
                    float screenX = x * m00 + y * m10 + z * m20 + m30;
                    float screenY = x * m01 + y * m11 + z * m21 + m31;
                    float screenZ = x * m02 + y * m12 + z * m22 + m32;
                    float w = x * m03 + y * m13 + z * m23 + m33;
                    float inv, scaled, relX, relY, relZ, cardX, cardY, halfW, halfH, nearX, nearY;

                    if (w < 0.1f) {
                        goto next;
                    }
                    inv = 1.0f / w;
                    scaled = size * inv;
                    relX = screenX * inv;
                    relY = screenY * inv;
                    relZ = screenZ * inv;
                    halfW = scaleX * scaled;
                    halfH = scaleY * scaled;
                    cardX = centerX + relX;
                    cardY = centerY + relY;
                    x0 = (int)(cardX - halfW);
                    y0 = (int)(cardY - halfH);
                    x1 = (int)(cardX + halfW);
                    y1 = (int)(cardY + halfH);
                    depth = (int)(centerZ + relZ);
                    nearX = fabsf(relX) - halfW;
                    nearY = fabsf(relY) - halfH;
                    if (limitX < nearX || limitY < nearY) {
                        goto next;
                    }
                } while (0);
                {
                    unsigned int color = p->color | ((int)(life * 255.9f * life) << 24);
                    unsigned int turn = p->cell & 7;
                    unsigned int first = turns.corners[turn].first;
                    unsigned int last = turns.corners[turn].last;

                    PUT_CARD(vertices, color, first, x0, y0, last, x1, y1, depth);
                    vertices += 2;
                }
next:
                p++;
            }
        } while (p != last);
        block->count = last - ((GCS_BLAST_Particle *)block->data + block->first);
    }
    return (void *)(vertices - (SpriteVertex *)data);
}
