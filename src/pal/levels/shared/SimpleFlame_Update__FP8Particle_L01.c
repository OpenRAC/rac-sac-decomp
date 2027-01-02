/* SimpleFlame_Update__FP8Particle -- 1624 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves, turns, shrinks and fades a flame for a frame, relative to its parent if it has one, and frees it
 * when its life runs out. The second function moves, fades and draws the sparks of the
 * system every frame and frees the dead ones.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SimpleSpark_Spawn__FPC4VEC4T0PC18SimpleSpark_Paramsb_L16.c.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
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

/* The size of a texture, in texels. */
typedef struct TexelSize {
    unsigned short width;                   /* 0x00 */
    unsigned short height;                  /* 0x02 */
} TexelSize;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    TexelSize size;                         /* 0x04 */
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

extern unsigned int PAR_GetSystemMaterial__Fi(int system);

static __inline__ void StopDropping(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

/* The motion of a flame, kept behind the drawn part of the particle. */
typedef struct FlameMotion {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float life;                             /* 0x18 */
    int unk_1C;
    float stepSin;                          /* 0x20 */
    float stepCos;                          /* 0x24 */
    int startAlpha;                         /* 0x28 */
    int endAlpha;                           /* 0x2C */
    float shrink;                           /* 0x30 */
    const MATRIX4 *parent;                  /* 0x34 */
    float fade;                             /* 0x38 */
    float fadeStep;                         /* 0x3C */
} FlameMotion;

typedef struct Particle {
    char pad_00[8];
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
    float sinA;                             /* 0x1C */
    float cosA;                             /* 0x20 */
    FlameMotion motion;                     /* 0x24 */
} Particle;

typedef struct UpdatingParticle {
    void *particle;                         /* 0x00 */
} UpdatingParticle;

extern UpdatingParticle g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *p);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

/* The larger of two values, by reference. */
static __inline__ const float *MaxRef(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

/* Takes an amount from a value, down to zero. */
static __inline__ void Shrink(float *value, float amount)
{
    float zero;

    *value -= amount;
    zero = 0.0f;
    *value = *MaxRef(&zero, value);
}

/* Releases a particle and clears the pointer to it; the one being updated is only marked as gone. */
#define DESTROY_PARTICLE(p) \
    do { \
        if ((p) != 0) { \
            if ((p) == g_part_updatingPar.particle) { \
                g_part_updatingPar.particle = 0; \
            } else { \
                PAR_UnitDestroy__FPv(p); \
            } \
            (p) = 0; \
        } \
    } while (0)

void SimpleFlame_Update__FP8Particle(Particle *p)
{
    FlameMotion *m = &p->motion;
    float sinA, cosA, stepSin, stepCos;

    m->life -= 1.0f / 25.0f;
    if (m->life <= 0.0f) {
        DESTROY_PARTICLE(p);
        return;
    }
    Vec3Add(&m->pos, &m->velocity);
    Shrink(&p->size, m->shrink);
    cosA = p->cosA;
    sinA = p->sinA;
    stepSin = m->stepSin;
    stepCos = m->stepCos;
    p->cosA = stepCos * cosA - stepSin * sinA;
    p->sinA = stepCos * sinA + stepSin * cosA;
    p->color = (p->color & 0xFFFFFF) | (((int)((float)(p->motion.endAlpha - p->motion.startAlpha) * m->fade) + p->motion.startAlpha) << 24);
    if (m->parent != 0) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&p->pos, m->parent, &m->pos);
    } else {
        p->pos.x = m->pos.x;
        p->pos.y = m->pos.y;
        p->pos.z = m->pos.z;
    }
    m->fade += m->fadeStep;
}

typedef struct SparkParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    float pad_20;
    float endSize;                          /* 0x24 */
    float sizeScale;                        /* 0x28 */
    float cosA;                             /* 0x2C */
    float sinA;                             /* 0x30 */
    float cosStep;                          /* 0x34 */
    float sinStep;                          /* 0x38 */
    float drag;                             /* 0x3C */
    float colorScale[4];                    /* 0x40 */
    unsigned char color[4];                 /* 0x50 */
} SparkParticle;

static __inline__ unsigned int PackColor(unsigned int alpha, unsigned int blue, unsigned int green, unsigned int red)
{
    unsigned int color = alpha << 24;

    color |= blue << 16;
    color |= green << 8;
    color |= red;
    return color;
}

/* A texture size packed in one word: the width in the low half. */
static __inline__ unsigned int PackedWidth(unsigned int size) { size &= 0xFFFF; return size; }

#define PackedHeight(size) (((size) >> 16) & 0xFFFF)

/* Moves, fades and draws the sparks of the system for a frame, and frees the dead ones. */
static int func_L01_151F70(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    unsigned int texels;
    PAR_Group *node;

    {
        DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;

        mgr->dropObjs = 1;
        mgr->dropRate = 80.0f;
    }
    texels = context->size.width | (context->size.height << 16);
    for (node = group->next; node != group; node = node->next) {
        SparkParticle *first = (SparkParticle *)node->data + node->first;
        SparkParticle *last = first + node->count;
        SparkParticle *p = first;

        do {
            float life = p->life;

            if (life < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    last--;
                    *p = *last;
                }
            } else {
                VEC3 pos;
                float velX = p->velocity.x * p->drag;
                float velZ = p->velocity.z * p->drag;
                float x = p->pos.x + velX;
                float y = p->pos.y + p->velocity.y;
                float z = p->pos.z + velZ;
                float ss = p->sinStep;
                float cs = p->cosStep;
                float c = p->cosA;
                float s = p->sinA;
                float cosA = cs * c - ss * s;
                float sinA = cs * s + ss * c;
                float size;
                unsigned int red, green, blue, alpha, color, material;

                SetVec3(&p->pos, x, y, z);
                p->life = life - p->decay;
                p->velocity.x = velX;
                p->velocity.z = velZ;
                alpha = (unsigned int)((float)p->color[0] + p->colorScale[0] * life);
                blue = (unsigned int)((float)p->color[1] + p->colorScale[1] * life);
                green = (unsigned int)((float)p->color[2] + p->colorScale[2] * life);
                red = (unsigned int)((float)p->color[3] + p->colorScale[3] * life);
                p->cosA = cosA;
                p->sinA = sinA;
                color = PackColor(alpha, blue, green, red);
                size = p->endSize + life * p->sizeScale;
                SetVec3(&pos, x, y, z);
                material = PAR_GetSystemMaterial__Fi(group->system);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, material, size, size, color, cosA, sinA, 0,
                    0.0f / (float)context->size.width, (float)PackedWidth(texels) / (float)context->size.width,
                    0.0f / (float)context->size.height, (float)PackedHeight(texels) / (float)context->size.height);
                p++;
            }
        } while (p != last);
        node->count = last - first;
        node->first = first - (SparkParticle *)node->data;
    }
    StopDropping(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
