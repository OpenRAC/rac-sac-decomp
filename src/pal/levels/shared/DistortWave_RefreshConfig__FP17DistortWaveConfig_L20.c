/* DistortWave_RefreshConfig__FP17DistortWaveConfig -- 1728 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Computes the sine and the cosine of the angle a wave turns in one frame. The
 * second function moves, turns and grows the wave particles of a group, removes
 * the dead ones and draws the ones that are on screen as rotated cards.
 *
 * Adapted from rac-sac-decomp src/levels/02_timing/func_L02_0FE8D8.c.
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

typedef struct { float m[4][4]; } MATRIX4;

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

typedef struct DistortWaveConfig {
    char pad_00[0x18];
    unsigned int period;                    /* 0x18 */
    char pad_1C[0x24];
    float sinStep;                          /* 0x40 */
    float cosStep;                          /* 0x44 */
} DistortWaveConfig;

typedef struct WaveParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float gravity;                          /* 0x24 */
    float endSize;                          /* 0x28 */
    float sizeScale;                        /* 0x2C */
    float cosA;                             /* 0x30 */
    float sinA;                             /* 0x34 */
    float cosStep;                          /* 0x38 */
    float sinStep;                          /* 0x3C */
    float alphaScale;                       /* 0x40 */
    float drag;                             /* 0x44 */
    float dragY;                            /* 0x48 */
    const MATRIX4 *matrix;                  /* 0x4C */
} WaveParticle;

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos,
    unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused,
    float u0, float u1, float v0, float v1);

static __inline__ void BeginDrop(float rate)
{
    DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;

    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

static __inline__ void EndDrop(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The sine of an angle of a half turn at most, from its cosine. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    return angle < 0.0f ? -sine : sine;
}

void DistortWave_RefreshConfig__FP17DistortWaveConfig(DistortWaveConfig *config)
{
    float angle = 6.2831855f / (float)config->period;
    float cosine = cosf(angle);
    float sine = SinFromCos(angle, cosine);

    config->cosStep = cosine;
    config->sinStep = sine;
}

/* Projects the center of a turned card and jumps to `skip` when the card is
 * behind the eye or entirely outside of the view limits. */
#define SKIP_OFF_SCREEN(x, y, z, size, cosA, sinA, skip)                            \
    do {                                                                            \
        float screenX = (x) * m00 + (y) * m10 + (z) * m20 + m30;                    \
        float screenY = (x) * m01 + (y) * m11 + (z) * m21 + m31;                    \
        float w = (x) * m03 + (y) * m13 + (z) * m23 + m33;                          \
        float inv, half, halfX, halfY, dx, dy;                                      \
        float cosX, sinX, sinY, cosY;                                               \
                                                                                    \
        if (w < 0.1f) {                                                             \
            goto skip;                                                              \
        }                                                                           \
        inv = 1.0f / w;                                                             \
        half = (size) * inv;                                                        \
        dx = fabsf(screenX * inv);                                                  \
        dy = fabsf(screenY * inv);                                                  \
        halfX = scaleX * half;                                                      \
        halfY = scaleY * half;                                                      \
        cosX = (cosA) * halfX;                                                      \
        sinX = (sinA) * halfX;                                                      \
        sinY = (sinA) * halfY;                                                      \
        cosY = (cosA) * halfY;                                                      \
        dx -= fabsf(cosX);                                                          \
        dx -= fabsf(sinX);                                                          \
        dy -= fabsf(sinY);                                                          \
        dy -= fabsf(cosY);                                                          \
        if (limitX < dx || limitY < dy) {                                           \
            goto skip;                                                              \
        }                                                                           \
    } while (0)

/* Moves, turns and draws the waves of a group for a frame, and frees the dead ones. */
static int func_L20_0F4918(void *data, int unused, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    unsigned int width, height;
    PAR_Group *node;

    BeginDrop(80.0f);
    render = context->render;
    width = context->width;
    height = context->height;
    limitX = render->limitX;
    limitY = render->limitY;
    scaleX = render->scaleX;
    scaleY = render->scaleY;
    m00 = render->m[0][0];
    m01 = render->m[0][1];
    m03 = render->m[0][3];
    m10 = render->m[1][0];
    m11 = render->m[1][1];
    m13 = render->m[1][3];
    m20 = render->m[2][0];
    m21 = render->m[2][1];
    m23 = render->m[2][3];
    m30 = render->m[3][0];
    m31 = render->m[3][1];
    m33 = render->m[3][3];
    for (node = group->next; node != group; node = node->next) {
        WaveParticle *first = (WaveParticle *)node->data + node->first;
        WaveParticle *last = first + node->count;
        WaveParticle *p = first;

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
                VEC3 *velocity = &p->velocity;
                float drag = p->drag;
                float dragY = p->dragY;
                float velX = velocity->x * drag;
                float velZ = velocity->z * drag;
                float velY = velocity->y * dragY - p->gravity;
                float x, y, z, c, s, cs, ss, cosA, sinA, size;
                unsigned int color, material;

                p->life = life - p->decay;
                velocity->x = velX;
                velocity->z = velZ;
                velocity->y = velY;
                SetVec3(&p->pos, p->pos.x + velX, p->pos.y + velY, p->pos.z + velZ);
                x = p->pos.x;
                y = p->pos.y;
                z = p->pos.z;
                if (p->matrix != 0) {
                    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, p->matrix, &p->pos);
                    x = pos.x;
                    y = pos.y;
                    z = pos.z;
                }
                ss = p->sinStep;
                cs = p->cosStep;
                c = p->cosA;
                s = p->sinA;
                cosA = cs * c - ss * s;
                sinA = cs * s + ss * c;
                size = p->endSize + life * p->sizeScale;
                p->sinA = sinA;
                p->cosA = cosA;
                SKIP_OFF_SCREEN(x, y, z, size, cosA, sinA, next);
                color = p->color | ((unsigned int)(p->alphaScale * life) << 24);
                SetVec3(&pos, x, y, z);
                material = PAR_GetSystemMaterial__Fi(group->system);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, material, size, size, color, cosA, sinA, 0,
                    0.0f / (float)context->width, (float)width / (float)context->width,
                    0.0f / (float)context->height, (float)height / (float)context->height);
            next:
                p++;
            }
        } while (p != last);
        node->count = last - first;
        node->first = first - (WaveParticle *)node->data;
    }
    EndDrop(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
