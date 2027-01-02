/* DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode -- 896 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Allocates a 3D draw object, unpacks 16-bit normalized vertices with packed
 * texture coordinates into it (optionally scaling and offsetting the
 * coordinates), and returns the object, or null when an allocation fails. The
 * colour stored per vertex is not used.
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
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *mgr, int *index, const void *params);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *obj, unsigned int material, int cull);
typedef struct UV { float u, v; } UV;
typedef struct MATRIX43 { float m[4][3]; } MATRIX43;

typedef union AVecF {
    u128 q;
    struct { float x, y, z, w; } f;
} AVecF;

typedef struct DVert {
    AVecF pos;                              /* 0x00 */
    UV uv;                                  /* 0x10 */
    APERGBA color;                          /* 0x18 */
} DVert;

extern const u128 _10AVec3Const$ZERO;
extern const UV _10AVec2Const$ZERO;
extern const APERGBA _12ApeRGBAConst$WHITE;
extern int AllocateMtx__14DrawObjManagerRC8MATRIX43(DrawObjManager *mgr, const MATRIX43 *mtx);
extern DVert *AllocateNVert__14DrawObjManagerib(DrawObjManager *mgr, int count, int usePool);
extern DVert *GetVert__C7DrawObji(const DrawObj *obj, int i);

static __inline__ void SetPos(DVert *self, float x, float y, float z)
{
    self->pos.f.x = x;
    self->pos.f.y = y;
    self->pos.f.z = z;
}

static __inline__ void SetUV(DVert *self, float u, float v)
{
    self->uv.u = u;
    self->uv.v = v;
}

static __inline__ void CopyUV(UV *self, const UV *other)
{
    self->u = other->u;
    self->v = other->v;
}

static __inline__ void Vert_Init(DVert *self)
{
    self->pos.q = _10AVec3Const$ZERO;
    CopyUV(&self->uv, &_10AVec2Const$ZERO);
    self->color = _12ApeRGBAConst$WHITE;
}

static __inline__ void Vert_Copy(DVert *self, const DVert *other)
{
    self->pos.q = other->pos.q;
    CopyUV(&self->uv, &other->uv);
    self->color = other->color;
}

static __inline__ void SetColor(APERGBA *c, unsigned int v)
{
    c->c[0] = v;
    c->c[1] = v >> 8;
    c->c[2] = v >> 16;
    c->c[3] = v >> 24;
}

static __inline__ void SetObjColor(DrawObj *obj, unsigned int color)
{
    obj->flags.colored = 1;
    SetColor(&obj->color, color);
}

static __inline__ void SetObjMtx(DrawObj *obj, const MATRIX43 *mtx)
{
    DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;

    obj->mtx = &mgr->mtx[AllocateMtx__14DrawObjManagerRC8MATRIX43(mgr, mtx)];
}

static __inline__ int CullToAgx(int cull)
{
    switch (cull) {
    case 0: return 1;
    case 1: return 0;
    case 2: return 2;
    default: return 2;
    }
}

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00: u in the low half, v in the high half */
    unsigned int color;                     /* 0x04 */
    short x;                                /* 0x08 */
    short y;                                /* 0x0A */
    short z;                                /* 0x0C */
    short pad_0E;
} DRAW_VertexUVColorPos;

DrawObj *DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVColorPos *src, unsigned int count, const MATRIX43 *mtx,
    const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cull)
{
    int index;
    DrawObj *obj;
    DVert *d;
    DVert *verts;
    int i;
    const DRAW_VertexUVColorPos *s;

    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, 0);
    if (obj == 0) {
        return 0;
    }
    SetObjMtx(obj, mtx);
    SetObjColor(obj, color);
    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, CullToAgx(cull));
    verts = AllocateNVert__14DrawObjManagerib(_14DrawObjManager$s_singletonInstance.instance, count, obj->flags.is2D);
    if (obj->verts == 0) {
        obj->verts = (DrawVert *)verts;
    }
    if (verts != 0) {
        obj->nVerts = count;
        for (i = 0; i < (int)count; i++) {
            DVert v;
            DVert *p = GetVert__C7DrawObji(obj, i);

            Vert_Init(&v);
            Vert_Copy(p, &v);
        }
    }
    if (verts == 0) {
        return 0;
    }
    if (scale != 0 && offset != 0) {
        s = src;
        d = (DVert *)obj->verts;
        do {
            SetPos(d, s->x * (1.0f / 32767.0f), s->y * (1.0f / 32767.0f), s->z * (1.0f / 32767.0f));
            SetUV(d, (int)(s->uv & 0xFFFF) * (1.0f / 32767.0f) * scale->u + offset->u, (int)(s->uv >> 16) * (1.0f / 32767.0f) * scale->v + offset->v);
            s++;
            d++;
        } while (--count);
    } else {
        s = src;
        d = (DVert *)obj->verts;
        do {
            SetPos(d, s->x * (1.0f / 32767.0f), s->y * (1.0f / 32767.0f), s->z * (1.0f / 32767.0f));
            SetUV(d, (int)(s->uv & 0xFFFF) * (1.0f / 32767.0f), (int)(s->uv >> 16) * (1.0f / 32767.0f));
            s++;
            d++;
        } while (--count);
    }
    return obj;
}
