/* ZillaBotBeam_Stop__Fv -- 2736 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Stops the four line groups of the giant robot's beam. The drawing of the glow at the end of
 * the beam and the bouncing chips particle system follow it in the original file.
 * Adapted from rac-sac-decomp src/levels/08_snowboard/AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if_L08.c.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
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
    DrawObj obj3D[0x400];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x400];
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

/* Reads the screen center, the culling limits, the scales and the projection matrix of the view. */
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

struct Line_Group;

extern unsigned char D_L05_00203AAC;        /* the beam is on */
extern struct Line_Group D_L05_00338C70;
extern struct Line_Group D_L05_00338BB0;
extern struct Line_Group D_L05_00338C10;
extern struct Line_Group D_L05_00338CD0;
extern VEC3 D_L05_00338D30;                 /* where the sparks are drawn */
extern VEC3 D_L05_00338D40;                 /* where the glow is drawn */
extern int g_ParticleTextureHandles[];

extern void Line_Stop__FP10Line_Group(struct Line_Group *lines);
extern int rand(void);
extern float cosf(float x);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(unsigned int material, int blend);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
struct DRAW_Card;
extern struct DRAW_Card *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

void ZillaBotBeam_Stop__Fv(void)
{
    if (D_L05_00203AAC) {
        Line_Stop__FP10Line_Group(&D_L05_00338C70);
        Line_Stop__FP10Line_Group(&D_L05_00338BB0);
        Line_Stop__FP10Line_Group(&D_L05_00338C10);
        Line_Stop__FP10Line_Group(&D_L05_00338CD0);
        D_L05_00203AAC = 0;
    }
}

/* A random value between two limits. */
static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + (float)rand() * (1.0f / 2147483648.0f) * range;
}

static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* Draws the glow at the end of the beam: a white core, two red halos and five red sparks. */
static void func_L05_0E6F88(void)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[259], 0, 0, 1, 1, 0, 2, 10, 0);
    unsigned int i;

    {
        float angle = RandomRange(-3.1415927f, 3.1415927f);
        float cosA = cosf(angle);
        float sinA = SineOf(angle, cosA);

        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(DRAW_GetRenderContext__Fb(0), &D_L05_00338D40, material, 3.5f, 3.5f, 0xFFFFFFFF, cosA, sinA, 0, 0.0f, 1.0f, 0.0f, 1.0f);
    }
    material = DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(material, 3);
    for (i = 0; i < 2; i++) {
        float angle = RandomRange(-3.1415927f, 3.1415927f);
        float cosA = cosf(angle);
        float sinA = SineOf(angle, cosA);

        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(DRAW_GetRenderContext__Fb(0), &D_L05_00338D40, material, 7.0f, 7.0f, 0xFF0000FF, cosA, sinA, 0, 0.0f, 1.0f, 0.0f, 1.0f);
    }
    material = DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(material, 3);
    material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[27]);
    for (i = 0; i < 5; i++) {
        float angle = RandomRange(-3.1415927f, 3.1415927f);
        float cosA = cosf(angle);
        float sinA = SineOf(angle, cosA);

        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(DRAW_GetRenderContext__Fb(0), &D_L05_00338D30, material, 1.0f, 1.0f, 0xFF0000FF, cosA, sinA, 0, 0.0f, 1.0f, 0.0f, 1.0f);
    }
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

/* Projects a square card on the screen; goes on with the next particle when the card is not visible. */
#define PROJECT_CARD(half) do { \
    float x = px * m00 + py * m10 + pz * m20 + m30; \
    float y = px * m01 + py * m11 + pz * m21 + m31; \
    float z = px * m02 + py * m12 + pz * m22 + m32; \
    float w = px * m03 + py * m13 + pz * m23 + m33; \
    float inv, scaled, relX, relY, relZ, screenX, screenY, halfW, halfH, nearX, nearY; \
    if (w < 0.1f) \
        goto next; \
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
        goto next; \
} while (0)

static int func_L05_0E7328(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
            PROJECT_CARD(half);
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
