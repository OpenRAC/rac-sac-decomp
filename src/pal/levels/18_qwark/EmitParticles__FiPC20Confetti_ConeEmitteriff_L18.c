/* EmitParticles__FiPC20Confetti_ConeEmitteriff -- 3632 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits pieces of confetti into a cone around an axis, each one with its own size, life, speed, color,
 * cell of the texture, facing and spin. The function that follows moves the chips of a group, lets them
 * bounce on the ground and draws them as cards.
 * As in the retail code, the random number for the height of a piece also places the next piece on its radius.
 * As in the retail code, the function that follows also writes every sprite to the start of the vertex buffer.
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
    DrawObj obj3D[0x109];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1000];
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

/* Loads the screen center, the culling limits, the scales and the projection matrix. */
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

/* The look and the behavior of the pieces of confetti. */
typedef struct Confetti_Config {
    float lifeMin;                          /* 0x00 */
    float field_04;                         /* 0x04 */
    float fadeTime;                         /* 0x08 */
    float widthMin;                         /* 0x0C */
    float field_10;                         /* 0x10 */
    float heightMin;                        /* 0x14 */
    float field_18;                         /* 0x18 */
    int columns;                            /* 0x1C */
    int rows;                               /* 0x20 */
    unsigned char flag_24;                  /* 0x24 */
    float spinMin;                          /* 0x28 */
    float field_2C;                         /* 0x2C */
    float speedMin;                         /* 0x30 */
    char pad_34[0x10];
    float speedRange;                       /* 0x44: the ranges are per unit of rand() */
    float spinRange;                        /* 0x48 */
    float lifeRange;                        /* 0x4C */
    float widthRange;                       /* 0x50 */
    float heightRange;                      /* 0x54 */
    float cellWidth;                        /* 0x58 */
    float cellHeight;                       /* 0x5C */
} Confetti_Config;

typedef struct Confetti_ConeEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    VEC3 axis;                              /* 0x14 */
    float minCosine;                        /* 0x20 */
    const Confetti_Config *config;          /* 0x24 */
    const unsigned int *colors;             /* 0x28 */
    int numColors;                          /* 0x2C */
} Confetti_ConeEmitter;

typedef struct Confetti_Particle {
    float spinSine, spinCosine;             /* 0x00 */
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    VEC3 vel;                               /* 0x10 */
    int flag_1C;                            /* 0x1C */
    VEC3 spinAxis;                          /* 0x20 */
    float fadeRate;                         /* 0x2C */
    char pad_30[0x10];
    float time;                             /* 0x40 */
    float rate;                             /* 0x44 */
    const Confetti_Config *config;          /* 0x48 */
    unsigned int color;                     /* 0x4C */
    float u0, u1;                           /* 0x50 */
    float v0, v1;                           /* 0x58 */
    float height;                           /* 0x60 */
    float width;                            /* 0x64 */
    VEC3 left;                              /* 0x68 */
    VEC3 up;                                /* 0x74 */
    VEC3 at;                                /* 0x80 */
    VEC3 pos;                               /* 0x8C */
} Confetti_Particle;

extern int rand(void);
extern float cosf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis, float cosine, float turn);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *at, const VEC3 *up);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void SineCosine(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = SineOf(angle, c);

    *cosine = c;
    *sine = s;
}

static __inline__ float Max(float a, float b)
{
    float sum = a + b;
    float difference = b - a;

    return (sum + fabsf(difference)) * 0.5f;
}

/* A random number below a limit, or 0 when there is no limit. */
static __inline__ int RandBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

/* A random unit vector. */
static __inline__ void RandDirection(VEC3 *out)
{
    float turn, cosine, sine, ring;

    out->z = rand() * (2.0f * 4.656613e-10f) - 1.0f;
    turn = rand() * (6.2831855f * 4.656613e-10f) - 3.1415927f;
    cosine = cosf(turn);
    sine = SineOf(turn, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void VEC_CopyTo(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void EmitParticles__FiPC20Confetti_ConeEmitteriff(int system, const Confetti_ConeEmitter *e, int wanted, float age, float step)
{
    int count;
    float radiusRand = rand();
    const Confetti_Config *config = e->config;
    const unsigned int *colors = e->colors;
    int numColors = e->numColors;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float speedMin = config->speedMin;
    float speedRange = config->speedRange;
    float spinMin = config->spinMin;
    float spinRange = config->spinRange;
    float lifeMin = config->lifeMin;
    float lifeRange = config->lifeRange;
    float widthMin = config->widthMin;
    float widthRange = config->widthRange;
    float heightMin = config->heightMin;
    float heightRange = config->heightRange;
    float cosineMin = e->minCosine;
    float cosineRange = (1.0f - cosineMin) * 4.656613e-10f;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;
    Confetti_Particle *parts;
    Confetti_Particle *p;
    Confetti_Particle *end;

    do {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        p = parts;
        end = p + count;
        while (p != end) {
            float cosineRand = rand();
            float speedRand = rand();
            float turnRand = rand();
            float spinRand = rand();
            float lifeRand = rand();
            float widthRand = rand();
            float heightRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float cosine = cosineMin + cosineRange * cosineRand;
            float speed = speedMin + speedRange * speedRand;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float spin = spinMin + spinRange * spinRand;
            float life = lifeMin + lifeRange * lifeRand;
            float width = widthMin + widthRange * widthRand;
            float height = heightMin + heightRange * heightRand;
            unsigned int color = colors[RandBelow(numColors)];
            float rate, fade, fadeRate, velX, velY, velZ, posX, posY, posZ;
            VEC3 dir;
            VEC3 up;

            rate = 1.0f / life;
            fade = 1.0f - (life - config->fadeTime) * rate;
            fadeRate = 1.0f / Max(fade, 0.01f);
            radiusRand = heightRand;
            MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&dir, &e->axis, cosine, turn);
            velX = dir.x * speed;
            velY = dir.y * speed;
            velZ = dir.z * speed;
            posX = centerX + dir.x * radius + velX * time;
            posY = centerY + dir.y * radius + velY * time;
            posZ = centerZ + dir.z * radius + velZ * time;
            RandDirection(&up);
            VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&p->left, &p->at, &up);
            VEC_CopyTo(&p->up, &up);
            VEC_Set(&p->pos, posX, posY, posZ);
            VEC_Set(&p->vel, velX, velY, velZ);
            p->time = 1.0f - time * rate;
            p->fadeRate = fadeRate;
            p->color = color;
            p->width = width;
            p->height = height;
            p->rate = rate;
            p->config = config;
            p->u0 = config->cellWidth * RandBelow(config->columns);
            p->u1 = p->u0 + config->cellWidth;
            p->v0 = config->cellHeight * RandBelow(config->rows);
            p->v1 = p->v0 + config->cellHeight;
            if (config->flag_24) {
                p->flag_1C = 1;
            } else {
                p->flag_1C = 0;
            }
            p->field_08 = 1.0f;
            p->field_0C = 0.0f;
            SineCosine(spin, &p->spinSine, &p->spinCosine);
            RandDirection(&p->spinAxis);
            time += step;
            p++;
        }
        wanted -= count;
    } while (wanted > 0);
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

/* The corners and the depth of a sprite on the screen; leaves when it is behind the camera or off screen. */
#define PROJECT_SPRITE(px, py, pz, half, hidden) \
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

/* The texture coordinates of two opposite corners. */
#define TEXEL_RATIOS(first, last, width, height) \
    (float)TEXEL_U(first) / (float)(width), (float)TEXEL_U(last) / (float)(width), \
    (float)TEXEL_V(first) / (float)(height), (float)TEXEL_V(last) / (float)(height)

static int func_L18_0F59E0(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
            PROJECT_SPRITE(px, py, pz, half, next);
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
                    half, half, color, 0, TEXEL_RATIOS(firstTexel, lastTexel, context->width, context->height));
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
