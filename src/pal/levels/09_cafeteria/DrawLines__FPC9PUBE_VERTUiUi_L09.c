/* DrawLines__FPC9PUBE_VERTUiUi -- 580 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws a coloured line list on the 2D layer: allocates a plain blended draw object with one vertex
 * per point and copies the points and the colour into it.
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
extern DrawObj *Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(DrawObjManager *mgr, int *index, const void *params);
static __inline__ void SetPosInt(AVec3 *pos, int x, int y, int z) { ((VEC3 *)pos)->x = x; ((VEC3 *)pos)->y = y; ((VEC3 *)pos)->z = z; }
extern const AVec3 _10AVec3Const$ZERO;
extern const AVec2 _10AVec2Const$ZERO;
extern const APERGBA _12ApeRGBAConst$WHITE;
extern DrawVert *AllocateNVert__14DrawObjManagerib(DrawObjManager *mgr, int count, int is2D);
extern DrawVert *GetVert__C7DrawObji(const DrawObj *obj, int index);

static __inline__ void CopyUv(AVec2 *dst, const AVec2 *src)
{
    dst->x = src->x;
    dst->y = src->y;
}

static __inline__ void InitVert(DrawVert *vert)
{
    vert->pos.q = _10AVec3Const$ZERO.q;
    CopyUv(&vert->uv, &_10AVec2Const$ZERO);
    vert->color = _12ApeRGBAConst$WHITE;
}

static __inline__ void CopyVert(DrawVert *dst, const DrawVert *src)
{
    dst->pos.q = src->pos.q;
    CopyUv(&dst->uv, &src->uv);
    dst->color = src->color;
}

static __inline__ void SetColor(APERGBA *dst, unsigned int color)
{
    dst->c[0] = color;
    dst->c[1] = color >> 8;
    dst->c[2] = color >> 16;
    dst->c[3] = color >> 24;
}

typedef struct PubeVert { short x, y, z; } PubeVert;

typedef struct RenderState {
    char pad_00[0x10];
    unsigned long long test;                /* 0x10 */
} RenderState;

typedef struct Material { char pad_00[0x58]; RenderState state; } Material;
extern void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(RenderState *state, int mode);
extern unsigned int GetPass2ALPHA__C14AglRenderState(const RenderState *state);
extern void SetPass2ALPHA__14AglRenderStateUi(RenderState *state, unsigned int alpha);
static __inline__ void CopyColor(APERGBA *dst, const APERGBA *src) { dst->c[0] = src->c[0]; dst->c[1] = src->c[1]; dst->c[2] = src->c[2]; dst->c[3] = src->c[3]; }
static __inline__ int IsClear(unsigned int c) { return (c >> 24) == 0; }

static __inline__ void SetBlendTest(RenderState *state, int mode, unsigned long long test)
{
    unsigned int alpha;

    SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, mode);
    alpha = GetPass2ALPHA__C14AglRenderState(state);
    state->test = test;
    SetPass2ALPHA__14AglRenderStateUi(state, alpha);
}

void DrawLines__FPC9PUBE_VERTUiUi(const PubeVert *points, unsigned int count, unsigned int color)
{
    int index;
    DrawObj *obj;
    DrawVert *verts;
    RenderState *state;
    unsigned int k;
    int i;

    if (count == 0) {
        return;
    }

    if (IsClear(color)) {
        return;
    }

    obj = Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, 0);
    if (!obj) {
        return;
    }
    verts = AllocateNVert__14DrawObjManagerib(_14DrawObjManager$s_singletonInstance.instance, count, obj->flags.is2D);
    if (!obj->verts) {
        obj->verts = verts;
    }
    if (verts) {
        obj->nVerts = count;

        i = 0;
        do {
            if (i < (int)count) {
                DrawVert blank;
                DrawVert *vert = GetVert__C7DrawObji(obj, i);

                InitVert(&blank);
                CopyVert(vert, &blank);
                i++;
            }
        } while (i < (int)count);
    }
    if (!verts) {
        return;
    }
    obj->material = _14DrawObjManager$s_singletonInstance.instance->plainMaterial;
    state = &((Material *)obj->material)->state;
    SetBlendTest(state, 2, 0x44);
    obj->prim = 2;
    obj->flags.f2 = 0;
    {
        APERGBA tint;
        DrawVert *v;

        SetColor(&tint, color);
        v = obj->verts;

        for (k = 0; k < count; k++) {
            const PubeVert *point = &points[k];
            CopyColor(&v[k].color, &tint);
            SetPosInt(&v[k].pos, point->x, point->y, 0);
        }
    }
}
