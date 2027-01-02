/* EmitParticles__FiPC21DECAL_CSUVRampEmitteriff -- 2440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits flat decals at random places inside a ring, each one turned so that its edges follow the ring.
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

/* Particle emitters and particle group renderers. */
typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10, in the group header only */
} PAR_Block;

typedef struct ViewInfo {
    float m[4][4];                          /* 0x00 */
    VEC3 side;                              /* 0x40 */
    char pad_4C[4];
    VEC3 up;                                /* 0x50 */
    char pad_5C[0x14];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    float centerZ;                          /* 0xC8 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} ViewInfo;

typedef struct PAR_DrawContext {
    ViewInfo *view;                         /* 0x00 */
    unsigned short tilesX;                  /* 0x04 */
    unsigned short tilesY;                  /* 0x06 */
} PAR_DrawContext;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float cosine, float sine, int flags,
    float u0, float u1, float v0, float v1);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* Lets the draw object pool drop part of the objects while particles are drawn. */
static __inline__ void BeginDrop(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

typedef struct DECAL_Life {
    float life0;                            /* 0x00 */
    float unused04;
    float size0;                            /* 0x08 */
    char pad_0C[0xC];
    float lifeRange;                        /* 0x18 */
    float sizeRange;                        /* 0x1C */
} DECAL_Life;

typedef struct DECAL_Ring {
    char pad_00[8];
    float areaMin;                          /* 0x08 */
    float areaRange;                        /* 0x0C */
} DECAL_Ring;

typedef struct DECAL_CSUVRampEmitter {
    const DECAL_Life *config;               /* 0x00 */
    const DECAL_Ring *ring;                 /* 0x04 */
    const VEC3 *center;                     /* 0x08 */
    const VEC3 *axisX;                      /* 0x0C */
    const VEC3 *axisY;                      /* 0x10 */
    const void *parent;                     /* 0x14 */
    float u0, u1, v0, v1;                   /* 0x18 */
} DECAL_CSUVRampEmitter;

typedef struct DECAL_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    const DECAL_Life *config;               /* 0x08 */
    int state;                              /* 0x0C */
    VEC3 pos;                               /* 0x10 */
    VEC3 axisX;                             /* 0x1C */
    VEC3 axisY;                             /* 0x28 */
    const void *parent;                     /* 0x34 */
    float u0, u1, v0, v1;                   /* 0x38 */
} DECAL_Particle;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct CARD_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float gravity;                          /* 0x24 */
    float size;                             /* 0x28 */
    float growth;                           /* 0x2C */
    float cosine, sine;                     /* 0x30 */
    float spinCosine, spinSine;             /* 0x38 */
    float alpha;                            /* 0x40 */
    float dragXZ;                           /* 0x44 */
    float dragY;                            /* 0x48 */
    const MATRIX4 *parent;                  /* 0x4C */
} CARD_Particle;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *dst, const MATRIX4 *m, const VEC3 *v);
extern DECAL_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(int system, const DECAL_CSUVRampEmitter *e, int wanted, float age, float step)
{
    int count;
    const DECAL_Life *config = e->config;
    const void *parent = e->parent;
    float areaMin = e->ring->areaMin;
    float areaRange = e->ring->areaRange;
    float lifeMin = config->life0;
    float lifeRange = config->lifeRange;
    float sizeMin = config->size0;
    float sizeRange = config->sizeRange;
    float centerX = e->center->x;
    float centerY = e->center->y;
    float centerZ = e->center->z;
    float axisXX = e->axisX->x;
    float axisXY = e->axisX->y;
    float axisXZ = e->axisX->z;
    float axisYX = e->axisY->x;
    float axisYY = e->axisY->y;
    float axisYZ = e->axisY->z;
    float time = age;
    DECAL_Particle *parts;
    DECAL_Particle *p;
    DECAL_Particle *end;

    // DrawFireCards, the renderer that follows, belongs to the same unit.
    rand();
    while (wanted > 0) {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float areaRand = rand();
            float angleRand = rand();
            float lifeRand = rand();
            float sizeRand = rand();
            float angle, area, life, size, cosine, sine, rate, radius;
            float x, y, z;
            float sizeXX, sizeXY, sizeXZ, sizeYX, sizeYY, sizeYZ;

            angle = angleRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            area = areaMin + areaRange * areaRand;
            life = lifeMin + lifeRange * lifeRand;
            size = sizeMin + sizeRange * sizeRand;
            cosine = cosf(angle);
            sine = SineOf(angle, cosine);
            rate = 1.0f / life;
            radius = sqrtf(area);
            x = centerX + (cosine * axisXX + sine * axisYX) * radius;
            y = centerY + (cosine * axisXY + sine * axisYY) * radius;
            z = centerZ + (cosine * axisXZ + sine * axisYZ) * radius;
            sizeXX = size * axisXX;
            sizeXY = size * axisXY;
            sizeXZ = size * axisXZ;
            sizeYX = size * axisYX;
            sizeYY = size * axisYY;
            sizeYZ = size * axisYZ;
            p->time = 1.0f - (1.0f - time) * rate;
            p->rate = rate;
            p->config = config;
            p->state = 0;
            p->parent = parent;
            p->u0 = e->u0;
            p->u1 = e->u1;
            p->v0 = e->v0;
            p->v1 = e->v1;
            VEC_Set(&p->pos, x, y, z);
            VEC_Set(&p->axisX, sizeXX, sizeXY, sizeXZ);
            VEC_Set(&p->axisY, sizeYX, sizeYY, sizeYZ);
            time += step;
        }
        wanted -= count;
    }
}

static __inline__ float TileU(const PAR_DrawContext *context, unsigned int column)
{
    return (float)column / context->tilesX;
}

static __inline__ float TileV(const PAR_DrawContext *context, unsigned int row)
{
    return (float)row / context->tilesY;
}

static __inline__ void VEC_Move(VEC3 *v, float x, float y, float z)
{
    v->x += x;
    v->y += y;
    v->z += z;
}

static int DrawFireCards(const void *unused0, int unused1, PAR_Block *group, PAR_DrawContext *context)
{
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    unsigned int tilesX, tilesY;
    ViewInfo *view;
    PAR_Block *block;

    BeginDrop(_14DrawObjManager$s_singletonInstance.instance, 80.0f);
    view = context->view;
    tilesX = context->tilesX;
    tilesY = context->tilesY;
    limitX = view->limitX;
    limitY = view->limitY;
    scaleX = view->scaleX;
    scaleY = view->scaleY;
    m00 = view->m[0][0];
    m01 = view->m[0][1];
    m03 = view->m[0][3];
    m10 = view->m[1][0];
    m11 = view->m[1][1];
    m13 = view->m[1][3];
    m20 = view->m[2][0];
    m21 = view->m[2][1];
    m23 = view->m[2][3];
    m30 = view->m[3][0];
    m31 = view->m[3][1];
    m33 = view->m[3][3];
    for (block = group->next; block != group; block = block->next) {
        CARD_Particle *begin = (CARD_Particle *)block->parts + block->first;
        CARD_Particle *end = begin + block->count;
        CARD_Particle *p = begin;

        do {
            float time, size, cosine, sine, x, y, w, inv, scale, screenX, screenY, edgeX, edgeY, sizeX, sizeY, x0, y0, x1, y1;
            float worldX, worldY, worldZ;
            unsigned int color;
            VEC3 pos;

            time = p->time;
            if (time < 0.0f) {
                if (p == begin) {
                    begin++;
                    p++;
                    goto check;
                }
                end--;
                *p = *end;
                continue;
            }
            {
            float velX, velY, velZ;
            float drag = p->dragXZ;

            velX = p->vel.x * drag;
            velZ = p->vel.z * drag;
            velY = p->vel.y * p->dragY - p->gravity;
            p->vel.x = velX;
            p->vel.z = velZ;
            p->vel.y = velY;
            p->time = time - p->rate;
            VEC_Move(&p->pos, velX, velY, velZ);
            worldX = p->pos.x;
            worldY = p->pos.y;
            worldZ = p->pos.z;
            }
            if (p->parent != 0) {
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, p->parent, &p->pos);
                worldX = pos.x;
                worldY = pos.y;
                worldZ = pos.z;
            }
            {
                float c = p->cosine, s = p->sine, ss = p->spinSine, sc = p->spinCosine;

                cosine = sc * c - ss * s;
                sine = sc * s + ss * c;
            }
            size = p->size + time * p->growth;
            p->sine = sine;
            p->cosine = cosine;
            do {
                x = worldX * m00 + worldY * m10 + worldZ * m20 + m30;
                y = worldX * m01 + worldY * m11 + worldZ * m21 + m31;
                w = worldX * m03 + worldY * m13 + worldZ * m23 + m33;
                if (w < 0.1f) {
                    goto next;
                }
                inv = 1.0f / w;
                scale = size * inv;
                screenX = x * inv;
                screenY = y * inv;
                sizeX = scaleX * scale;
                sizeY = scaleY * scale;
                x0 = cosine * sizeX;
                y0 = sine * sizeY;
                x1 = sine * sizeX;
                y1 = cosine * sizeY;
                edgeX = fabsf(screenX) - fabsf(x0) - fabsf(x1);
                edgeY = fabsf(screenY) - fabsf(y0) - fabsf(y1);
                if (edgeX > limitX || edgeY > limitY) {
                    goto next;
                }
            } while (0);
            color = p->color | ((unsigned int)(p->alpha * time) << 24);
            pos.x = worldX;
            pos.y = worldY;
            pos.z = worldZ;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosine, sine, 0,
                TileU(context, 0), TileU(context, tilesX), TileV(context, 0), TileV(context, tilesY));
        next:
            p++;
        check:;
        } while (p != end);
        block->count = end - begin;
        block->first = begin - (CARD_Particle *)block->parts;
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    return 0;
}
