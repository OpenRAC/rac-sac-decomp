/* DRAW_Draw2DCard__FPC4VEC3UiffUiif -- 536 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws a coloured, textured card of the given width and height that faces
 * the camera, and returns its draw object or null.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi_L05.c.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef union {
    u128 q;
    struct { float x, y, z, w; } f;
} AVec3;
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
    DrawObj obj3D[0x190];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x2000];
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
    AglTexture *hackInst[4];                /* +0xF4 */
    int hackMode;                           /* +0x104 */
    unsigned char dropObjs;                 /* +0x108 */
    float dropRate;                         /* +0x10C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

typedef struct DrawObj3DCreateParams {
    int vertCount;                          /* 0x00 */
    const VEC3 *pos;                        /* 0x04 */
    float radius;                           /* 0x08 */
} DrawObj3DCreateParams;

extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *mgr, int *index, const void *params);
extern int ForceAllocateMtx__14DrawObjManagerPP4AMtx(DrawObjManager *mgr, AMtx **mtx);
extern void ConvertToBillboardMtx__7DrawObj(DrawObj *obj);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *obj, unsigned int material, int cull);

/* The default constructor of the create parameters. */
static __inline__ void CreateParams_Init(DrawObj3DCreateParams *p)
{
    p->vertCount = 0;
    p->pos = 0;
    p->radius = 0.0f;
}

/* True when the object owns a matrix, after trying to give it one. */
static __inline__ unsigned char HasMtx(DrawObj *obj)
{
    int r;

    if (obj->mtx != &_14DrawObjManager$s_singletonInstance.instance->mtx[0]) {
        r = 1;
    } else {
        r = ForceAllocateMtx__14DrawObjManagerPP4AMtx(_14DrawObjManager$s_singletonInstance.instance, &obj->mtx);
    }
    return r;
}

static __inline__ void SetPoint(AVec3 *self, float x, float y, float z)
{
    self->f.x = x;
    self->f.y = y;
    self->f.z = z;
}

static __inline__ void SetUV(AVec2 *self, float u, float v)
{
    self->x = u;
    self->y = v;
}

static __inline__ void SetColor(APERGBA *self, unsigned int color)
{
    self->c[0] = color;
    self->c[1] = color >> 8;
    self->c[2] = color >> 16;
    self->c[3] = color >> 24;
}

/* Two triangles spanning the rectangle, centred on the origin. */
static __inline__ void SetCorners(DrawObj *obj, float x, float y)
{
    DrawVert *v = obj->verts;

    SetPoint(&v[0].pos, x, y, 0.0f);
    SetPoint(&v[2].pos, -x, -y, 0.0f);
    SetPoint(&v[1].pos, -x, y, 0.0f);
    SetPoint(&v[3].pos, -x, -y, 0.0f);
    SetPoint(&v[4].pos, x, -y, 0.0f);
    SetPoint(&v[5].pos, x, y, 0.0f);
}

static __inline__ void SetUVs(DrawObj *obj, float u0, float v0, float u1, float v1)
{
    DrawVert *v = obj->verts;

    SetUV(&v[0].uv, u1, v0);
    SetUV(&v[2].uv, u0, v1);
    SetUV(&v[1].uv, u0, v0);
    SetUV(&v[3].uv, u0, v1);
    SetUV(&v[4].uv, u1, v1);
    SetUV(&v[5].uv, u1, v0);
}

DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle)
{
    DrawObj3DCreateParams params;
    int index;
    DrawObj *obj;
    float size;
    float hw, hh;

    CreateParams_Init(&params);
    params.vertCount = 6;
    params.pos = pos;
    size = h;
    if (h < w) {
        size = w;
    }
    params.radius = size * 1.5f;
    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, &params);
    if (obj == 0) {
        return 0;
    }
    if (HasMtx(obj)) {
        SetPoint(&obj->mtx->row[3], pos->x, pos->y, pos->z);
        ConvertToBillboardMtx__7DrawObj(obj);
    }
    obj->flags.colored = 1;
    SetColor(&obj->color, color);
    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 0);
    obj->prim = 3;
    obj->flags.f2 = 0;
    hw = w * 0.5f;
    hh = h * 0.5f;
    SetCorners(obj, hw * 2.0f, hh * 2.0f);
    SetUVs(obj, 0.0f, 0.0f, 1.0f, 1.0f);
    return obj;
}
