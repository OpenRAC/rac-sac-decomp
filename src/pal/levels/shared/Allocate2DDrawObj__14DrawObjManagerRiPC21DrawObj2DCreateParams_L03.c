/* Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams -- 872 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes the next 2D draw object, applies the pending overrides (material,
 * colour, layer, vignette) and the current scissor area, and reserves its
 * vertices when asked to; returns null when the pool is full.
 */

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
extern DrawObj *Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(DrawObjManager *mgr, int *index, const void *params);

typedef struct DrawObj2DCreateParams {
    unsigned int nVerts;                    /* 0x00 */
} DrawObj2DCreateParams;

extern const AVec3 _10AVec3Const$ZERO;
extern const AVec2 _10AVec2Const$ZERO;
extern const APERGBA _12ApeRGBAConst$WHITE;
extern void Reset__7DrawObj(DrawObj *self);
extern DrawVert *AllocateNVert__14DrawObjManagerib(DrawObjManager *self, int count, int usePool);
extern DrawVert *GetVert__C7DrawObji(const DrawObj *self, int i);

static __inline__ void SetUV(AVec2 *self, const AVec2 *other)
{
    self->x = other->x;
    self->y = other->y;
}

static __inline__ void SetPos(AVec3 *self, const AVec3 *other)
{
    self->q = other->q;
}

static __inline__ void InitVert(DrawVert *self)
{
    SetPos(&self->pos, &_10AVec3Const$ZERO);
    SetUV(&self->uv, &_10AVec2Const$ZERO);
    self->color = _12ApeRGBAConst$WHITE;
}

static __inline__ void CopyVert(DrawVert *self, const DrawVert *other)
{
    SetPos(&self->pos, &other->pos);
    SetUV(&self->uv, &other->uv);
    self->color = other->color;
}

static __inline__ void PutBlank(DrawVert *vert)
{
    DrawVert blank;

    InitVert(&blank);
    CopyVert(vert, &blank);
}

static __inline__ DrawVert *AllocateVerts(DrawObj *obj, int count)
{
    DrawVert *verts = AllocateNVert__14DrawObjManagerib(_14DrawObjManager$s_singletonInstance.instance, count, obj->flags.is2D);
    int i;

    if (obj->verts == 0) {
        obj->verts = verts;
    }
    if (verts != 0) {
        obj->nVerts = count;
        for (i = 0; i < count; i++) {
            PutBlank(GetVert__C7DrawObji(obj, i));
        }
    }
    return verts;
}

static __inline__ void PutMaterial(DrawObj *obj, AglTexture *material)
{
    obj->material = material;
}

static __inline__ void PutLayer(DrawObj *obj, int layer)
{
    obj->layer = layer;
}

static __inline__ void Set2D(DrawObj *obj)
{
    obj->flags.is2D = 1;
}

static __inline__ void SetF6(DrawObj *obj)
{
    obj->flags.f6 = 1;
}

static __inline__ void SetScissor(DrawObj *obj, unsigned char scissor)
{
    obj->flags.scissorOn = 1;
    obj->scissor = scissor;
}

static __inline__ void SetFirst(DrawObj *obj)
{
    obj->flags.scissorFirst = 1;
}

static __inline__ void SetColor(DrawObj *obj, const APERGBA *color)
{
    obj->flags.colored = 1;
    obj->color = *color;
}

DrawObj *Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(DrawObjManager *self, int *index, const void *params)
{
    if (self->n2D < 0x320) {
        *index = self->n2D;
        Reset__7DrawObj(&self->obj2D[*index]);
        if (!self->useHackMaterial) {
            PutMaterial(&self->obj2D[*index], self->material2D);
        } else {
            PutMaterial(&self->obj2D[*index], self->hackMaterial2D);
        }
        Set2D(&self->obj2D[*index]);
        if (self->useHackColor) {
            SetColor(&self->obj2D[*index], &self->hackColor);
        }
        if (!self->useHackLayer) {
            PutLayer(&self->obj2D[*index], 30);
        } else {
            PutLayer(&self->obj2D[*index], self->hackLayer);
        }
        if (self->vignette) {
            SetF6(&self->obj2D[*index]);
        }
        if (params != 0) {
            unsigned int count = ((const DrawObj2DCreateParams *)params)->nVerts;

            if (count < 2) {
                return 0;
            }
            if (AllocateVerts(&self->obj2D[*index], count) == 0) {
                return 0;
            }
        }
        if (self->scissorOn) {
            if (self->nScissor < 8) {
                SetScissor(&self->obj2D[*index], self->nScissor - 1);
                if (self->nScissored == 0) {
                    SetFirst(&self->obj2D[*index]);
                }
                self->nScissored++;
            }
        }
        self->n2D++;
        self->useHackMaterial = 0;
        self->useHackColor = 0;
        return &self->obj2D[*index];
    }
    self->useHackMaterial = 0;
    self->useHackColor = 0;
    return 0;
}
