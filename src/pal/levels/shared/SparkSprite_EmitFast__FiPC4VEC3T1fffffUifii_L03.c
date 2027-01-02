/* SparkSprite_EmitFast__FiPC4VEC3T1fffffUifii -- 1008 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits one fast spark sprite with its position, velocity, size range, color
 * and texture flips. The second function ages the simple sparks of a group,
 * removes the dead ones and draws the others as 2D cards.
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
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);

extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, int index, float u0, float v0, float u1, float v1);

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

typedef struct FastSpark {
    float life;                             /* 0x00 */
    float lifeStep;                         /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float sizeEnd;                          /* 0x24 */
    float sizeRange;                        /* 0x28 */
    float gravity;                          /* 0x2C */
    float stretch;                          /* 0x30 */
    float alpha;                            /* 0x34 */
    int uv0;                                /* 0x38 */
    int uv1;                                /* 0x3C */
} FastSpark;

typedef struct SimpleSpark {
    float life;                             /* 0x00 */
    float lifeStep;                         /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float gravity;                          /* 0x28 */
} SimpleSpark;

extern FastSpark *PAR_Emit__FPiii(int *count, int index, int wanted);

void SparkSprite_EmitFast__FiPC4VEC3T1fffffUifii(int index, const VEC3 *pos, const VEC3 *vel, float sizeStart,
    float sizeEnd, float gravity, float duration, float fade, unsigned int color, float stretch, int flipU, int flipV),
    *SparkSprite_DrawSimple(void *context, int unused, PAR_Group *group);

void SparkSprite_EmitFast__FiPC4VEC3T1fffffUifii(int index, const VEC3 *pos, const VEC3 *vel, float sizeStart,
    float sizeEnd, float gravity, float duration, float fade, unsigned int color, float stretch, int flipU, int flipV)
{
    int count;
    int width;
    int height;
    int u0, u1, v0, v1;
    FastSpark *p = PAR_Emit__FPiii(&count, index, 1);

    if (count != 0) {
        unsigned int material = PAR_GetSystemMaterial__Fi(index);
        int w, h;

        DRAW_GetTextureSize__FPiT0i(&width, &height, material >> 20);
        w = width;
        h = height;
        if (flipU) {
            u0 = w;
            u1 = 0;
        } else {
            u1 = w;
            u0 = 0;
        }
        if (flipV) {
            v1 = 0;
            v0 = h;
        } else {
            v1 = h;
            v0 = 0;
        }
        p->life = 1.0f;
        p->lifeStep = 1.0f / duration;
        p->pos = *pos;
        p->vel = *vel;
        p->color = color & 0xFFFFFF;
        p->sizeEnd = sizeEnd;
        p->sizeRange = sizeStart - sizeEnd;
        p->gravity = gravity;
        p->stretch = stretch;
        p->alpha = duration / fade * 255.9f;
        p->uv0 = u0 | (v0 << 16);
        p->uv1 = u1 | (v1 << 16);
    }
}

static void *SparkSprite_DrawSimple(void *context, int unused, PAR_Group *group)
{
    ParBlock *block;
    SimpleSpark *p;
    SimpleSpark *last;

    BeginDrop(70.0f);
    for (block = group->next; block != group; block = block->next) {
        p = (SimpleSpark *)block->data + block->start;
        last = p + block->count;
        do {
            float life = p->life;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                VEC3 pos;
                float x, y, z, size;

                p->life = life - p->lifeStep;
                x = p->pos.x + p->vel.x * life;
                y = p->pos.y + p->vel.y * life + p->gravity * life * life;
                z = p->pos.z + p->vel.z * life;
                size = p->size * life;
                pos.x = x;
                pos.y = y;
                pos.z = z;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos,
                    PAR_GetSystemMaterial__Fi(group->material), size, size, p->color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
                p++;
            }
        } while (p != last);
        block->count = last - ((SimpleSpark *)block->data + block->start);
    }
    EndDrop(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
