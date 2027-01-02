/* Update__10IdleSearchf -- 2168 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns an idle enemy slowly from side to side. At each end of the swing it plays the waiting
 * animation for a while, then the turning animation again.
 *
 * The particle system that follows in the original file is here too: chips that fall, bounce on
 * the ground a few times and go away below it. The original code never moves on in the vertex
 * list, so each chip overwrites the vertices of the one before; the source keeps this.
 *
 * Adapted from rac-sac-decomp src/levels/08_snowboard/AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if_L08.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;
struct AglTexture;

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
    DrawObj obj3D[0x300];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x300];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1800];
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
    int fontTex[2];                         /* +0x58 */
    AglTexture *mapHidden;                  /* +0x60 */
    AglTexture *mapReveal;                  /* +0x64 */
    unsigned char levelLoaded;              /* +0x68 */
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;                      /* +0x83 */
    unsigned char useHackColor;             /* +0x87 */
    unsigned char useHackMaterial;          /* +0x88 */
    unsigned char hackLayer;                /* +0x89 */
    unsigned char useHackLayer;             /* +0x8A */
    unsigned char vignette;                 /* +0x8B */
    Scissor scissor[8];                     /* +0x8C */
    unsigned char scissorOn;                /* +0xCC */
    unsigned char nScissor;                 /* +0xCD */
    unsigned short nScissored;              /* +0xCE */
    StreamTxt stream[2];                    /* +0xD0 */
    StreamTable streamTable[2];             /* +0xE0 */
    int wF0;
    AglTexture *hackInst[4];        /* +0xF4 */
    int hackMode;                           /* +0x104 */
    unsigned char dropObjs;                 /* +0x108 */
    float dropRate;                         /* +0x10C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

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

typedef struct Moby {
    VEC3 right;                             /* 0x00 */
    float field_0C;
    VEC3 forward;                           /* 0x10 */
    float field_1C;
    VEC3 up;                                /* 0x20 */
    float field_2C;
} Moby;

typedef struct IdleSearchConfig {
    unsigned int turnAnim;                  /* 0x00 */
    unsigned int waitAnim;                  /* 0x04 */
    int unk_08;
    int waitFrames;                         /* 0x0C */
} IdleSearchConfig;

/* The swing is a vector that turns by a fixed step on each frame. */
typedef struct IdleSearchData {
    float speed;                            /* 0x00 */
    float angle;                            /* 0x04 */
    float stepCos;                          /* 0x08 */
    float stepSin;                          /* 0x0C */
    int waitFrames;                         /* 0x10 */
} IdleSearchData;

typedef struct IdleSearchOwner {
    char pad_00[0xC];
    IdleSearchData *data;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} IdleSearchOwner;

typedef struct IdleSearch {
    int unk_00;
    IdleSearchOwner *owner;                 /* 0x04 */
    int unk_08;
    const IdleSearchConfig *config;         /* 0x0C */
} IdleSearch;

extern float cosf(float x);
extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void LeftMulRotateAxisYInternal__FP4VEC3T0PC4VEC3T2ff(VEC3 *outX, VEC3 *outZ, const VEC3 *inX, const VEC3 *inZ, float sinA, float cosA);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

static __inline__ void RotateAxisY(Moby *moby, float angle)
{
    float cosA = cosf(angle);
    float sinA = sqrtf(1.0f - cosA * cosA);

    if (angle < 0.0f)
        sinA = -sinA;
    LeftMulRotateAxisYInternal__FP4VEC3T0PC4VEC3T2ff(&moby->right, &moby->up, &moby->right, &moby->up, sinA, cosA);
}

void Update__10IdleSearchf(IdleSearch *self, float dt)
{
    IdleSearchData *data = self->owner->data;
    Moby *moby = self->owner->moby;

    if (data->waitFrames > 0) {
        if (--data->waitFrames <= 0)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->turnAnim, 0.125f, 0, 1, 0.0f);
    } else {
        float angle = data->angle;
        float speed = data->speed;
        float newAngle = data->stepCos * angle + data->stepSin * speed;
        float newSpeed = data->stepCos * speed - data->stepSin * angle;

        data->angle = newAngle;
        data->speed = newSpeed;
        RotateAxisY(moby, newAngle - angle);
        MOBY_Moved__FP4Moby(moby);
        if ((speed >= 0.0f && newSpeed <= 0.0f) || (speed <= 0.0f && newSpeed >= 0.0f)) {
            data->waitFrames = self->config->waitFrames;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->waitAnim, 0.125f, 0, 1, 0.0f);
        }
    }
}

/* The particle system that follows in the original file. */

/* One corner of a sprite, in the layout of the display lists. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00: two halves, in texels */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} SpriteVertex;

/* The projection of the frame with the screen center and the depth column, for the systems that write their sprites themselves. */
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

#define TEXEL_U(texel) ((texel) & 0xFFFF)
#define TEXEL_V(texel) (((texel) >> 16) & 0xFFFF)

/* The corners and the depth of a sprite on the screen; leaves for the label when it is not in view. */
#define PROJECT_CHIP(px, py, pz, half, hidden) \
    do { \
        float x = (px) * m00 + (py) * m10 + (pz) * m20 + m30; \
        float y = (px) * m01 + (py) * m11 + (pz) * m21 + m31; \
        float z = (px) * m02 + (py) * m12 + (pz) * m22 + m32; \
        float w = (px) * m03 + (py) * m13 + (pz) * m23 + m33; \
        float inv, scaled, relX, relY, relZ, screenX, screenY, halfW, halfH, nearX, nearY; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = (half) * inv; \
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

static int func_L27_0ED2E0(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
            PROJECT_CHIP(px, py, pz, half, next);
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
                    half, half, color, 0, (float)TEXEL_U(firstTexel) / (float)context->width, (float)TEXEL_U(lastTexel) / (float)context->width,
                    (float)TEXEL_V(firstTexel) / (float)context->height, (float)TEXEL_V(lastTexel) / (float)context->height);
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
