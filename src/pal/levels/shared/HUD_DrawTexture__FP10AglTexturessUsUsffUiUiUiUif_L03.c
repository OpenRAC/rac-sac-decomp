/* HUD_DrawTexture__FP10AglTexturessUsUsffUiUiUiUif -- 1940 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws a texture on the HUD as a rectangle centred on the given position,
 * scaled and rotated, with one colour per corner.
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
extern DrawObj *Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(DrawObjManager *mgr, int *index, const void *params);

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* A quad or triangle corner relative to the centre of a HUD shape. */
typedef struct HudPoint { short x, y, z; } HudPoint;

/* Fixed-point number with 11 fraction bits. */
static __inline__ int FxFromFloat(float f)
{
    int whole;

    if (f == 1.0f) {
        return 0x800;
    }
    if (f == 0.0f) {
        return 0;
    }
    whole = (int)f;
    return (int)((f - whole) * 2047.0f) | (whole << 11);
}

static __inline__ int FxMul(float f, int fx)
{
    int value = (int)f;

    if (fx == 0x800) {
        return value;
    }
    return (value * fx) >> 11;
}

/* Parabolic sine approximation for angles in [-pi, pi]. */
static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float smooth;
    float magnitude = EeAbs(a);
    float y;

    square *= a;
    linear *= a;
    square *= magnitude;
    y = linear + square;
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

extern void HUD_SetGuWidgetRenderState__Fv(void);
extern int g_HudLastRenderState;
extern int g_HudLastRenderStateDirty;

static __inline__ void SetPosInt(AVec3 *pos, int x, int y, int z)
{
    ((VEC3 *)pos)->x = x;
    ((VEC3 *)pos)->y = y;
    ((VEC3 *)pos)->z = z;
}

extern const AVec3 _10AVec3Const$ZERO;
extern const AVec2 _10AVec2Const$ZERO;
extern const APERGBA _12ApeRGBAConst$WHITE;
extern DrawVert *AllocateNVert__14DrawObjManagerib(DrawObjManager *mgr, int count, int is2D);
extern DrawVert *GetVert__C7DrawObji(const DrawObj *obj, int index);
typedef struct HudUv { unsigned short u, v; } HudUv;
extern DrawObj *Get2DDrawObj__14DrawObjManageri(DrawObjManager *mgr, int index);

static __inline__ void SetUV(AVec2 *self, const AVec2 *other)
{
    self->x = other->x;
    self->y = other->y;
}

static __inline__ void SetPosQ(AVec3 *self, const AVec3 *other)
{
    self->q = other->q;
}

static __inline__ void InitVert(DrawVert *self)
{
    SetPosQ(&self->pos, &_10AVec3Const$ZERO);
    SetUV(&self->uv, &_10AVec2Const$ZERO);
    self->color = _12ApeRGBAConst$WHITE;
}

static __inline__ void CopyVert(DrawVert *self, const DrawVert *other)
{
    SetPosQ(&self->pos, &other->pos);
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

static __inline__ void SetColor(APERGBA *dst, unsigned int color)
{
    dst->c[0] = color;
    dst->c[1] = color >> 8;
    dst->c[2] = color >> 16;
    dst->c[3] = color >> 24;
}

static __inline__ void HudEnableState4(void)
{
    if (!(g_HudLastRenderStateDirty & 4) || !(g_HudLastRenderState & 4)) {
        g_HudLastRenderStateDirty |= 4;
        g_HudLastRenderState |= 4;
    }
}

static __inline__ void SetUv(AVec2 *uv, float u, float v)
{
    uv->x = u;
    uv->y = v;
}

void HUD_DrawTexture__FP10AglTexturessUsUsffUiUiUiUif(AglTexture *texture, short x, short y, unsigned short width,
    unsigned short height, float scaleX, float scaleY, unsigned int color0, unsigned int color1,
    unsigned int color2, unsigned int color3, float angle)
{
    int fxScaleX;
    int fxScaleY;
    int fxCos;
    int fxSin;
    int i;
    DrawObj *obj;
    DrawVert *vert;

    HUD_SetGuWidgetRenderState__Fv();
    _14DrawObjManager$s_singletonInstance.instance->useHackMaterial = 0;
    HudEnableState4();
    fxScaleX = FxFromFloat(scaleX);
    fxScaleY = FxFromFloat(scaleY);
    fxCos = FxFromFloat(FastCos(angle));
    fxSin = FxFromFloat(FastSin(angle));
    {
    int halfW = width >> 1;
    int halfH = height >> 1;
    HudPoint points[4] = {
        {-halfW, -halfH}, {halfW, -halfH}, {-halfW, halfH}, {halfW, halfH}
    };
    unsigned int colors[4] = {color0, color1, color2, color3};
    unsigned short texW = texture->width;
    unsigned short texH = texture->height;
    HudUv uvs[4] = {{0, 0}, {texW, 0}, {0, texH}, {texW, texH}};
    int index;

    if (Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, 0)) {
        obj = Get2DDrawObj__14DrawObjManageri(_14DrawObjManager$s_singletonInstance.instance, index);
        if (AllocateVerts(obj, 4)) {
            obj->prim = 4;
            obj->flags.f2 = 0;
            obj->texture = texture;
            vert = obj->verts;
            for (i = 0; i < 4; i++) {
                DrawVert *v = &vert[i];
                int rotatedX;
                int rotatedY;

                SetUv(&v->uv, (float)uvs[i].u / (float)texW, (float)uvs[i].v / (float)texH);
                SetColor(&v->color, colors[i]);
                SetPosInt(&v->pos, points[i].x, points[i].y, points[i].z);
                ((VEC3 *)&vert[i])->x = FxMul(((VEC3 *)&vert[i])->x, fxScaleX);
                ((VEC3 *)&vert[i])->y = FxMul(((VEC3 *)&vert[i])->y, fxScaleY);
                rotatedX = FxMul(((VEC3 *)&vert[i])->x, fxCos) - FxMul(((VEC3 *)&vert[i])->y, fxSin);
                rotatedY = FxMul(((VEC3 *)&vert[i])->y, fxCos) + FxMul(((VEC3 *)&vert[i])->x, fxSin);
                ((VEC3 *)&vert[i])->x = rotatedX + x;
                ((VEC3 *)&vert[i])->y = rotatedY + y;
                ((VEC3 *)&vert[i])->z = 0.0f;
            }
        }
    }
    }
}
