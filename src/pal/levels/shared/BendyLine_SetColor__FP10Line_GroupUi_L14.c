/* BendyLine_SetColor__FP10Line_GroupUi -- 3256 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets the color of a bendy line. The second function builds the triangle strip
 * of a line: a ribbon that follows its points, turned towards the camera, with
 * a scrolling texture and optionally transparent ends. The third one belongs to
 * the particle system that follows: it moves the chips of a group, lets them
 * bounce on the ground, and draws the ones that are on screen.
 *
 * Adapted from rac-sac-decomp src/levels/08_snowboard/AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if_L08.c.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[4];
    int id;                                 /* 0x14 */
    char pad_18[0x18];
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct DrawVert {
    AVec3 pos;                              /* 0x00 */
    AVec2 uv;                               /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                        /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    AglTexture *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    short nVerts;                           /* 0x14 */
    short pad_16;
    AMtx *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct BinMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    void *data;                             /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
} BinMap;

typedef struct Scissor {
    unsigned short x, y, w, h;
} Scissor;

typedef struct StreamTxt {
    int id;                                 /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
} StreamTxt;

typedef struct StreamTable {
    const char **names;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
} StreamTable;

typedef struct DrawObjManager {
    int tex0;                               /* 0x00 */
    int tex1;                               /* 0x04 */
    DrawObj obj3D[0x200];
    DrawObj obj2D[0x320];
    AMtx mtx[0x200];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1400];
    int nVert;                              /* +0x00 */
    AglTexture *defMaterial;                /* +0x04 */
    AglTexture *material2D;                 /* +0x08 */
    void *m0C;
    void *m10;
    void *m14;
    void *m18;
    AglTexture *hackMaterial2D;             /* +0x1C */
    AglTexture *plainMaterial;              /* +0x20 */
    void *m24;
    void *m28;
    BinMap textures;
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    int fontTex[0xD7];
    AglTexture *mapHidden;
    AglTexture *mapReveal;
    unsigned char levelLoaded;
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;
    unsigned char useHackColor;
    unsigned char useHackMaterial;
    unsigned char hackLayer;
    unsigned char useHackLayer;
    unsigned char vignette;
    Scissor scissor[8];
    unsigned char scissorOn;
    unsigned char nScissor;
    unsigned short nScissored;
    StreamTxt stream[2];
    StreamTable streamTable[2];
    int wF0;
    AglTexture *hackInst[4];
    int hackMode;
    unsigned char dropObjs;
    float dropRate;
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[3][4];                       /* 0x40 */
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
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

extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

/* One corner of a sprite, in the layout of the display lists. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00: two halves, in texels */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} SpriteVertex;

/* Loads the screen center, the culling limits and the projection of a view. */
#define LOAD_FULL_VIEW(view) \
    centerX = (view)->front.x; \
    centerY = (view)->front.y; \
    centerZ = (view)->front.z; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m02 = (view)->m[0][2]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m12 = (view)->m[1][2]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m22 = (view)->m[2][2]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m32 = (view)->m[3][2]; \
    m33 = (view)->m[3][3]


/* Lets the manager drop some of the draw objects while a system is drawn. */
static __inline__ void StartDropping(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

static __inline__ void StopDropping(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
}

/* The look of a line. */
typedef struct Line_Config {
    float startWidth;                       /* 0x00 */
    float endWidth;                         /* 0x04 */
    float textureStep;                      /* 0x08 */
    float scrollSpeed;                      /* 0x0C */
    unsigned char fadeEnds;                 /* 0x10 */
} Line_Config;

typedef struct Line_Settings {
    const VEC3 *points;                     /* 0x00 */
    int count;                              /* 0x04 */
    const Line_Config *config;              /* 0x08 */
    float scroll;                           /* 0x0C */
    unsigned int color;                     /* 0x10 */
} Line_Settings;

typedef struct Line_Group {
    PAR_Group group;                        /* 0x00 */
    Line_Settings line;                     /* 0x14 */
} Line_Group;

typedef struct Line_Joint {
    float life;                             /* 0x00 */
    float along;                            /* 0x04: 0 at the start width, 1 at the end width */
    char pad_08[0xC];
} Line_Joint;

/* A position in the blocks of a group. */
typedef struct PAR_ParticleIterator {
    PAR_Group *block;                       /* 0x00 */
    Line_Joint *particle;                   /* 0x04 */
} PAR_ParticleIterator;

typedef struct Line_Vertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
} Line_Vertex;

extern const VEC3 G_AtVector;
extern int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *start, const PAR_Group *group, int stride, int lifeOffset);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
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

/* Writes one vertex of the strip. */
#define PUT_VERTEX(vertex, uValue, vValue, colorValue, xValue, yValue, zValue) \
    do { \
        (vertex)->u = (uValue); \
        (vertex)->v = (vValue); \
        (vertex)->color = (colorValue); \
        (vertex)->pos.x = (xValue); \
        (vertex)->pos.y = (yValue); \
        (vertex)->pos.z = (zValue); \
    } while (0)

void BendyLine_SetColor__FP10Line_GroupUi(Line_Group *self, unsigned int color)
{
    self->line.color = color;
}

static int func_L14_161EC8(Line_Vertex *vertices, int vertexCount, Line_Group *self, const PAR_UpdateAndTesselateContext *context)
{
    PAR_ParticleIterator start;
    VEC3 lastDirection;
    VEC3 pos;
    VEC3 tangent;
    VEC3 direction;
    VEC3 nextPos;
    Line_Settings *line;
    const Line_Config *config;
    const VEC3 *points;
    PAR_Group *block;
    Line_Joint *joint;
    Line_Vertex *vertex;
    int count;
    Line_Vertex *lastVertex;
    unsigned int color, endColor;
    float x, y, z;                          /* the second edge of the last pair */
    float scroll, u;
    int index;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&start, &self->group, sizeof(Line_Joint), 0))
        return 0;
    points = self->line.points;
    block = start.block;
    joint = start.particle;
    line = &self->line;
    count = line->count;
    config = line->config;
    lastVertex = &vertices[vertexCount - 1];
    if (vertexCount < 4)
        return 0;
    vertex = vertices;
    PUT_VERTEX(vertex, 0.0f, 0.0f, 0, points[0].x, points[0].y, points[0].z);
    vertex++;
    x = 0.0f;
    scroll = line->scroll + config->scrollSpeed;
    y = 0.0f;
    z = 0.0f;
    line->scroll = scroll;
    if (scroll > 1.0f)
        line->scroll = scroll - 1.0f;
    u = line->scroll;
    color = line->color;
    endColor = color & 0xFFFFFF;
    Copy(&lastDirection, &G_AtVector);
    Copy(&pos, &points[0]);
    index = 0;
    for (;;) {
        int room = (lastVertex - vertex) / 2;
        int joints = block->count;
        Line_Joint *end;

        if (room < joints)
            joints = room;
        end = joint + joints;
        while (joint != end) {
            Line_Joint *next = joint + 1;
            float posX, posY, posZ, offsetX, offsetY, offsetZ, leftX, leftY, leftZ;
            float sideX, sideY, sideZ, lengthSquared, width;
            unsigned int jointColor;

            index++;
            if (next != end) {
                Copy(&nextPos, &points[index]);
                Sub(&direction, &nextPos, &pos);
                NormalizeOr(&direction, &direction, &lastDirection);
                /* The index starts at 1 here, so the average is always taken. */
                if (index == 0) {
                    Copy(&tangent, &direction);
                } else {
                    Add(&tangent, &direction, &lastDirection);
                    NormalizeOr(&tangent, &tangent, &lastDirection);
                }
            } else {
                Copy(&tangent, &lastDirection);
            }
            posX = pos.x;
            posY = pos.y;
            posZ = pos.z;
            {
                const DRAW_RenderContext *render = context->render;
                float dx = posX - render->eye.x;
                float dy = posY - render->eye.y;
                float dz = posZ - render->eye.z;
                float tx = tangent.x;
                float ty = tangent.y;
                float tz = tangent.z;

                sideX = dy * tz - dz * ty;
                sideY = dz * tx - dx * tz;
                sideZ = dx * ty - dy * tx;
            }
            lengthSquared = sideX * sideX + sideY * sideY + sideZ * sideZ;
            jointColor = color;
            if (config->fadeEnds && (index == 1 || index == count))
                jointColor = endColor;
            width = (config->endWidth - config->startWidth) * joint->along + config->startWidth;
            if (lengthSquared > 1.0000001e-06f)
                width /= sqrtf(lengthSquared);
            offsetX = sideX * width;
            offsetY = sideY * width;
            offsetZ = sideZ * width;
            leftX = posX + offsetX;
            leftY = posY + offsetY;
            leftZ = posZ + offsetZ;
            x = posX - offsetX;
            y = posY - offsetY;
            z = posZ - offsetZ;
            {
                Line_Vertex *second = vertex + 1;

                PUT_VERTEX(vertex, u, 0.0f, jointColor, leftX, leftY, leftZ);
                PUT_VERTEX(second, u, 1.0f, jointColor, x, y, z);
                vertex += 2;
            }
            u += config->textureStep;
            joint = next;
            Copy(&pos, &nextPos);
            Copy(&lastDirection, &direction);
        }
        block = block->next;
        if (block != &self->group)
            joint = (Line_Joint *)block->data + block->first;
        else
            break;
    }
    PUT_VERTEX(vertex, 0.0f, 0.0f, 0, x, y, z);
    vertex++;
    return vertex - vertices;
}

/* The mirror images of a sprite. */
typedef enum ChipMirror { CHIP_PLAIN, CHIP_FLIPPED_Y, CHIP_FLIPPED_BOTH, CHIP_FLIPPED_X } ChipMirror;

typedef struct ChipParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float groundY;                          /* 0x20 */
    float gravity;                          /* 0x24 */
    float bounce;                           /* 0x28 */
    float friction;                         /* 0x2C */
    unsigned int firstTexel;                /* 0x30: two halves, in texels */
    unsigned int lastTexel;                 /* 0x34 */
    unsigned short mirror;                  /* 0x38 */
    unsigned short bounces;                 /* 0x3A */
} ChipParticle;

/* The two halves of a texel position. */
#define TEXEL_U(texel) ((texel) & 0xFFFF)
#define TEXEL_V(texel) (((texel) >> 16) & 0xFFFF)

/* Projects a square card: its corners and depth on the screen, or a jump when it is behind the camera or off screen. */
#define PROJECT_CARD(px, py, pz, half, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float z = px * m02 + py * m12 + pz * m22 + m32; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, relX, relY, relZ, screenX, screenY, halfW, halfH, nearX, nearY; \
\
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = half * inv; \
        relX = x * inv; \
        relY = y * inv; \
        relZ = z * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        screenX = centerX + relX; \
        screenY = centerY + relY; \
        x0 = (int)(screenX - halfW); \
        y0 = (int)(screenY - halfH); \
        x1 = (int)(screenX + halfW); \
        y1 = (int)(screenY + halfH); \
        depth = (int)(centerZ + relZ); \
        nearX = fabsf(relX) - halfW; \
        nearY = fabsf(relY) - halfH; \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

static __inline__ void SetFirstCard(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    v->uv = uv;
    v->x = x;
    v->y = y;
    v->z = z;
    v->color = color;
}

static __inline__ void SetLastCard(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    do {
        v->uv = uv;
        v->x = x;
        v->y = y;
        v->z = z;
        v->color = color;
    } while (0);
}

static __inline__ void SetCard(SpriteVertex *v, unsigned int color, unsigned int firstUv, int x0, int y0, unsigned int lastUv, int x1, int y1, int z)
{
    do {
        SetFirstCard(&v[0], firstUv, color, x0, y0, z);
        SetLastCard(&v[1], lastUv, color, x1, y1, z);
    } while (0);
}

static int func_L14_1624C8(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    StartDropping(_14DrawObjManager$s_singletonInstance.instance, 75.0f);
    view = context->render;
    LOAD_FULL_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        ChipParticle *first = (ChipParticle *)node->data + node->first;
        ChipParticle *end = first + node->count;
        ChipParticle *p = first;

        do {
            float velY = p->velocity.y - p->gravity;
            float velX = p->velocity.x;
            float velZ = p->velocity.z;
            float half = p->size;
            float groundY = p->groundY;
            float px = p->pos.x + velX;
            float py = p->pos.y + velY;
            float pz = p->pos.z + velZ;
            int x0, y0, x1, y1, depth;
            VEC3 pos;

            if (py < groundY) {
                if (p->bounces) {
                    p->bounces--;
                    velX *= p->friction;
                    p->velocity.x = velX;
                    velY *= -p->bounce;
                    py = groundY + groundY - py;
                    velZ *= p->friction;
                    p->velocity.z = velZ;
                } else if (py + half < groundY) {
                    if (p == first) {
                        first++;
                        goto next;
                    }
                    *p = *--end;
                    continue;
                }
            }
            p->velocity.y = velY;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            PROJECT_CARD(px, py, pz, half, next);
            {
                unsigned int color = p->color;
                unsigned int firstTexel = p->firstTexel;
                unsigned int lastTexel = p->lastTexel;

                if (p->mirror == CHIP_PLAIN) {
                    SetCard(vertices, color, firstTexel, x0, y0, lastTexel, x1, y1, depth);
                } else if (p->mirror == CHIP_FLIPPED_Y) {
                    SetCard(vertices, color, firstTexel, x0, y1, lastTexel, x1, y0, depth);
                } else if (p->mirror == CHIP_FLIPPED_BOTH) {
                    SetCard(vertices, color, firstTexel, x1, y1, lastTexel, x0, y0, depth);
                } else {
                    SetCard(vertices, color, firstTexel, x1, y0, lastTexel, x0, y1, depth);
                }
                pos.x = px;
                pos.y = py;
                pos.z = pz;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    half, half, color, 0,
                    (float)TEXEL_U(firstTexel) / (float)context->width, (float)TEXEL_U(lastTexel) / (float)context->width, (float)TEXEL_V(firstTexel) / (float)context->height, (float)TEXEL_V(lastTexel) / (float)context->height);
            }
next:
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (ChipParticle *)node->data;
    }
    StopDropping(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
