/* DRAW_DrawTaperedCylinder__FiffPC8MATRIX43PC2UVT4UiUifb -- 1968 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the side of a cylinder whose two ends may have different radii, as a textured triangle
 * strip. The shape starts at the origin or is centred on it. The size limits are worked out but, as in
 * the retail code, not handed to the allocation.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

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

extern const u128 _10AVec3Const$ZERO;
extern const UV _10AVec2Const$ZERO;
extern const APERGBA _12ApeRGBAConst$WHITE;
extern int AllocateMtx__14DrawObjManagerRC8MATRIX43(DrawObjManager *mgr, const MATRIX43 *mtx);
extern DVert *AllocateNVert__14DrawObjManagerib(DrawObjManager *mgr, int count, int usePool);
extern DVert *GetVert__C7DrawObji(const DrawObj *obj, int i);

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

static __inline__ void SetPrim(DrawObj *obj, int prim)
{
    obj->prim = prim;
    obj->flags.f2 = 0;
}

/* The part of a number left over by a division by another. */
static __inline__ float Remainder(float a, float b)
{
    float turns = a / b;

    turns = (float)(int)turns;
    return a - turns * b;
}

/* Brings an angle back between minus pi and pi. */
static __inline__ float WrapAngle(float a)
{
    float half = a >= 0.0f ? 3.1415927f : -3.1415927f;

    a += half;
    a = Remainder(a, 6.2831855f);
    a -= half;
    return a;
}

/* Parabolic sine approximation for angles in [-pi, pi]. */
static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float smooth;
    float magnitude = EeAbs(a);
    float y = linear * a + square * a * magnitude;

    smooth = 0.225f;
    y += smooth * (y * EeAbs(y) - y);
    return y;
}

static __inline__ float FastCos(float a)
{
    a += 1.57079633f;
    if (a > 3.14159265f) {
        a -= 6.28318531f;
    }
    return FastSin(a);
}

extern int DRAW_GetCylinderSideVertexCount__Fi(int sides);
extern DrawObj *Get3DDrawObj__14DrawObjManageri(DrawObjManager *mgr, int index);

static __inline__ void CopyVec2(UV *self, const UV *other)
{
    self->u = other->u;
    self->v = other->v;
}

static __inline__ void SetPosQ(AVecF *self, const AVecF *other)
{
    self->q = other->q;
}

static __inline__ void InitVert(DVert *self)
{
    SetPosQ(&self->pos, (const AVecF *)&_10AVec3Const$ZERO);
    CopyVec2(&self->uv, &_10AVec2Const$ZERO);
    self->color = _12ApeRGBAConst$WHITE;
}

static __inline__ void CopyVert(DVert *self, const DVert *other)
{
    SetPosQ(&self->pos, &other->pos);
    CopyVec2(&self->uv, &other->uv);
    self->color = other->color;
}

static __inline__ void PutBlank(DVert *vert)
{
    DVert blank;

    InitVert(&blank);
    CopyVert(vert, &blank);
}

static __inline__ DVert *AllocateBlankVerts(DrawObj *obj, int count)
{
    DVert *verts = AllocateNVert__14DrawObjManagerib(_14DrawObjManager$s_singletonInstance.instance, count, obj->flags.is2D);
    int i;

    if (obj->verts == 0) {
        obj->verts = (DrawVert *)verts;
    }
    if (verts != 0) {
        obj->nVerts = count;
        for (i = 0; i < count; i++) {
            PutBlank(GetVert__C7DrawObji(obj, i));
        }
    }
    return verts;
}

/* Writes one pair of texture coordinates and moves on to those of the next vertex. */
static __inline__ void PutNextUV(UV **uv, float u, float v)
{
    (*uv)->u = u;
    (*uv)->v = v;
    *uv = (UV *)((char *)*uv + sizeof(DVert));
}

/* A vertex of a draw object. */
static __inline__ DVert *Vert(DrawObj *obj, int i)
{
    DVert *verts = (DVert *)obj->verts;

    return &verts[i];
}

void DRAW_DrawTaperedCylinder__FiffPC8MATRIX43PC2UVT4UiUifb(int sides, float topRadius, float bottomRadius,
    const MATRIX43 *mtx, const UV *uvMin, const UV *uvMax, unsigned int color, unsigned int material, float height,
    int centered)
{
    float step = 6.2831855f / (float)sides;
    DrawObj3DCreateParams params;
    int index;
    DrawObj *obj;
    int count;
    int k;

    CreateParams_Set(&params, 0, 0, 0.0f);
    params.vertCount = DRAW_GetCylinderSideVertexCount__Fi(sides);
    params.pos = (const VEC3 *)mtx->m[3];
    params.radius = topRadius > bottomRadius ? (topRadius > height ? topRadius : height)
        : (bottomRadius > height ? bottomRadius : height);
    params.radius *= 2.0f;
    if (Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, 0) == 0) {
        return;
    }
    obj = Get3DDrawObj__14DrawObjManageri(_14DrawObjManager$s_singletonInstance.instance, index);
    SetObjMtx(obj, mtx);
    SetObjColor(obj, color);
    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 0);
    count = DRAW_GetCylinderSideVertexCount__Fi(sides);
    if (AllocateBlankVerts(obj, count) != 0) {
        float half = height * 0.5f;
        float top = height;
        float bottom;
        float angle = 0.0f;
        float c0;
        float s0;
        float c;
        float s;
        float x0;
        float y0;
        float x1;
        float y1;
        float x2;
        float y2;
        float x3;
        float y3;
        int i;

        if (centered) {
            top = half;
        }
        bottom = 0.0f;
        if (centered) {
            bottom = -half;
        }
        c0 = FastCos(WrapAngle(angle));
        s0 = FastSin(WrapAngle(angle));
        c = FastCos(WrapAngle(angle + step));
        s = FastSin(WrapAngle(angle + step));
        x0 = topRadius * c0;
        y0 = topRadius * s0;
        x1 = bottomRadius * c0;
        y1 = bottomRadius * s0;
        x2 = topRadius * c;
        y2 = topRadius * s;
        x3 = bottomRadius * c;
        y3 = bottomRadius * s;
        SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 2);
        SetPrim(obj, 4);
        SetPos(Vert(obj, 0), x0, y0, top);
        SetPos(Vert(obj, 1), x1, y1, bottom);
        SetPos(Vert(obj, 2), x2, y2, top);
        SetPos(Vert(obj, 3), x3, y3, bottom);
        angle += step;
        k = 4;
        for (i = 1; i < sides; i++, angle += step) {
            c = FastCos(WrapAngle(angle + step));
            s = FastSin(WrapAngle(angle + step));
            x2 = topRadius * c;
            y2 = topRadius * s;
            x3 = bottomRadius * c;
            y3 = bottomRadius * s;
            SetPos(Vert(obj, k), x2, y2, top);
            k++;
            SetPos(Vert(obj, k), x3, y3, bottom);
            k++;
        }
    }
    {
        DVert *vert = (DVert *)obj->verts;
        UV *uv;
        float du;
        float u;
        unsigned int i;

        vert[0].uv.u = 0.0f;
        vert[0].uv.v = 1.0f;
        vert[1].uv.u = 0.0f;
        vert[1].uv.v = 0.0f;
        du = 1.0f / (float)(unsigned int)sides;
        u = du;
        vert[2].uv.u = u;
        vert[2].uv.v = 1.0f;
        vert[3].uv.u = u;
        vert[3].uv.v = 0.0f;
        i = 0;
        if (sides != 0) {
            uv = &vert[4].uv;
            do {
                u += du;
                PutNextUV(&uv, u, 1.0f);
                PutNextUV(&uv, u, 0.0f);
                i++;
            } while (i < sides);
        }
    }
}
