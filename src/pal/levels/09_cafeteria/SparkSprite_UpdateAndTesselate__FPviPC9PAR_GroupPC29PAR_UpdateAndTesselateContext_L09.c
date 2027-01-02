/* SparkSprite_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1000 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ages the spark sprites of a group: waits for their start delay, fades them
 * out, moves them with gravity and drag, spins them and grows them, then draws
 * each one as a rotated 2D card. Dead sparks are replaced by the last one.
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
    DrawObj obj3D[0x200];
    DrawObj obj2D[0x320];
    AMtx mtx[0x200];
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
    int fontTex[0xD7];                         /* +0x58 */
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

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
} ParBlock;

typedef ParBlock PAR_Group;
extern unsigned int PAR_GetSystemMaterial__Fi(int index);
extern unsigned int *PAR_GetSystemMaterialFormat__Fi(int index);

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);

extern float atan2f(float y, float x);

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

/* The camera of the frame being drawn. */
typedef struct Camera {
    float m[4][4];                          /* 0x00 */
    VEC3 axisX;                             /* 0x40 */
    int pad_4C;
    VEC3 axisY;                             /* 0x50 */
    int pad_5C;
    char pad_60[0x10];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    int pad_C8;
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} Camera;

typedef struct RenderContext {
    const Camera *camera;                   /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} RenderContext;

typedef struct SpriteFormat {
    unsigned int f0 : 10;
    unsigned int blend : 4;
    unsigned int f14 : 18;
} SpriteFormat;

typedef struct SparkSprite {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    short f18;                              /* 0x18 */
    signed char fadeStep;                   /* 0x1A */
    unsigned char delay;                    /* 0x1B */
    unsigned short life;                    /* 0x1C */
    unsigned short fadeStart;               /* 0x1E */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float spinSin;                          /* 0x28 */
    float spinCos;                          /* 0x2C */
    float stepSin;                          /* 0x30 */
    float stepCos;                          /* 0x34 */
    float sizeStep;                         /* 0x38 */
    float gravity;                          /* 0x3C */
    float drag;                             /* 0x40 */
} SparkSprite;

/* Wraps an angle to the range -3.1415927f .. 3.1415927f. */
static __inline__ float WrapAngle(float angle)
{
    float offset, turns;

    if (angle >= 0.0f) {
        offset = 3.1415927f;
    } else {
        offset = -3.1415927f;
    }
    angle += offset;
    turns = angle / 6.2831855f;
    turns = (int)turns;
    angle -= turns * 6.2831855f;
    return angle - offset;
}

void *SparkSprite_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int unused,
    PAR_Group *group, const RenderContext *context)
{
    ParBlock *block;
    ParBlock *next;
    SparkSprite *p;
    SparkSprite *last;

    BeginDrop(90.0f);
    ((SpriteFormat *)PAR_GetSystemMaterialFormat__Fi(group->material))->blend = 3;
    for (block = group->next, next = block->next; block != group; block = next, next = block->next) {
        p = (SparkSprite *)block->data + block->start;
        last = p + block->count;
        do {
            int delay = p->delay - 1;

            if (delay != 0) {
                p->delay = delay;
            } else {
                int life = p->life - 1;
                float x, y, z, sine, cosine, size, angle;
                float spinSin, spinCos, stepSin, stepCos;
                unsigned int color, material;
                VEC3 *vel;

                if (life <= 0) {
                    *p = *--last;
                    continue;
                }
                p->life = life;
                color = p->color;
                if (life < p->fadeStart) {
                    int alpha = (color >> 24) - p->fadeStep;

                    if (!(alpha > 0)) {
                        alpha = 0;
                    }
                    color = (color & 0xFFFFFF) | (alpha << 24);
                    p->color = color;
                }
                vel = &p->vel;
                x = vel->x;
                y = vel->y;
                z = vel->z;
                p->pos.x += x;
                p->pos.y += y;
                p->pos.z += z;
                y -= p->gravity;
                x *= p->drag;
                z *= p->drag;
                if (y > 0.0f) {
                    y *= p->drag;
                }
                vel->x = x;
                vel->y = y;
                vel->z = z;
                spinCos = p->spinCos;
                spinSin = p->spinSin;
                stepCos = p->stepCos;
                stepSin = p->stepSin;
                cosine = stepCos * spinCos - stepSin * spinSin;
                sine = stepCos * spinSin + stepSin * spinCos;
                p->spinSin = sine;
                p->spinCos = cosine;
                size = p->size + p->sizeStep;
                p->size = size;
                material = PAR_GetSystemMaterial__Fi(group->material);
                angle = cosine == 0.0f ? 0.0f : WrapAngle(atan2f(sine, cosine));
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &p->pos, material,
                    size, size, p->color, angle, 0, 0.0f, 1.0f, 0.0f, 1.0f);
            }
            p++;
        } while (p != last);
        block->count = last - ((SparkSprite *)block->data + block->start);
    }
    EndDrop(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
