/* DRAW_DrawRing__FiPC4VEC3ffP2UVPC2UVUiUiUi -- 868 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Builds a flat ring (a triangle strip of paired inner and outer vertices) as a
 * 3D draw object around a centre, with one colour per edge and an optional scale
 * and offset for the texture coordinate along the ring. Returns the draw object,
 * or null when none could be allocated.
 * The outer texture coordinate is written once before the test and again in
 * both branches: the retail code keeps both writes, so the first one is kept
 * here although it has no effect.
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

typedef struct DrawObj3DCreateParams {
    int vertCount;                          /* 0x00 */
    const VEC3 *pos;                        /* 0x04 */
    float radius;                           /* 0x08 */
} DrawObj3DCreateParams;

extern int AllocateMtx__14DrawObjManagerRC8MATRIX43(DrawObjManager *mgr, const MATRIX43 *mtx);

/* The default constructor of the create parameters. */
static __inline__ void CreateParams_Init(DrawObj3DCreateParams *p)
{
    p->vertCount = 0;
    p->pos = 0;
    p->radius = 0.0f;
}

static __inline__ void CreateParams_Set(DrawObj3DCreateParams *p, int vertCount, const VEC3 *pos, float radius)
{
    p->vertCount = vertCount;
    p->pos = pos;
    p->radius = radius;
}

static __inline__ void SetPos(DVert *self, float x, float y, float z)
{
    self->pos.f.x = x;
    self->pos.f.y = y;
    self->pos.f.z = z;
}

static __inline__ void SetObjMtx(DrawObj *obj, const MATRIX43 *mtx)
{
    DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;

    obj->mtx = &mgr->mtx[AllocateMtx__14DrawObjManagerRC8MATRIX43(mgr, mtx)];
}

extern int DRAW_GetRingVertexCount__Fi(int n);
extern void SetARGB__7ApeRGBAUi(APERGBA *self, unsigned int argb);
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);

static __inline__ void AssignUV(UV *self, float u, float v)
{
    self->u = u;
    self->v = v;
}

static __inline__ void AssignColor(APERGBA *self, unsigned int argb)
{
    APERGBA rgba;

    SetARGB__7ApeRGBAUi(&rgba, argb);
    *self = rgba;
}

DrawObj *DRAW_DrawRing__FiPC4VEC3ffP2UVPC2UVUiUiUi(int n, const VEC3 *pos, float innerRadius, float radius,
    UV *offset, const UV *scale, unsigned int innerColor, unsigned int outerColor, unsigned int material)
{
    MATRIX43 m;
    DrawObj3DCreateParams params;
    int index;
    DrawObj *obj;
    DVert *v;
    float step = (1.0f / (float)n) * 6.2831855f;
    float ratio = innerRadius / radius;
    float angle;
    int i;

    m.m[2][2] = 0.0f;
    m.m[0][0] = radius;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 1.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = 0.0f;
    m.m[1][2] = radius;
    m.m[3][0] = pos->x;
    m.m[3][1] = pos->y;
    m.m[3][2] = pos->z;
    angle = 0.0f;

    CreateParams_Init(&params);
    CreateParams_Set(&params, DRAW_GetRingVertexCount__Fi(n), pos, radius);
    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, &params);
    if (obj == 0) {
        return 0;
    }
    SetObjMtx(obj, &m);
    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 1);
    v = (DVert *)obj->verts;
    for (i = 0; i <= n; i++) {
        float c = cosf(angle);
        float s = sqrtf(1.0f - c * c);
        float t, x, y, next;

        if (angle < 0.0f) {
            s = -s;
        }
        t = (float)i / (float)n;
        x = ratio * c;
        y = ratio * s;
        AssignColor(&v[0].color, innerColor);
        SetPos(&v[0], x, y, 0.0f);
        if (scale != 0 && offset != 0) {
            AssignUV(&v[0].uv, t * scale->u + offset->u, 0.0f);
        } else {
            AssignUV(&v[0].uv, t, 0.0f);
        }
        x = c;
        y = s;
        AssignColor(&v[1].color, outerColor);
        SetPos(&v[1], x, y, 0.0f);
        AssignUV(&v[1].uv, t, 1.0f);
        if (scale != 0 && offset != 0) {
            AssignUV(&v[1].uv, t * scale->u + offset->u, 1.0f);
        } else {
            AssignUV(&v[1].uv, t, 1.0f);
        }
        v += 2;
        next = angle + step;
        angle = next - floorf(next * 0.15915494f + 0.5f) * 6.2831855f;
    }
    return obj;
}
