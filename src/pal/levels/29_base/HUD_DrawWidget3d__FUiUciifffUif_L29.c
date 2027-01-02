/* HUD_DrawWidget3d__FUiUciifffUif -- 2748 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws a widget of the loaded HUD file: a rectangle, a reference to another
 * widget at an offset, or a list of textured and coloured meshes, with a scale,
 * a rotation, a colour and an animation time.
 * The retail code also tests the time for zero twice, and the angle for zero once for the
 * cosine and again for the sine.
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

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

#define SKIP_NAME(p) if (D_L29_0026EF8A) (p)++
extern int HUD_DebugWidgetId;

extern unsigned int *D_L29_0026EFA4;
extern unsigned char D_L29_0026EF8A;
extern unsigned int D_L29_0026EF74;
extern unsigned int *HUD_ParseBoundingBox__FPUiPiN31f(unsigned int *src, int *left, int *top, int *right, int *bottom, float time);
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern void HUD_SetGuWidgetRenderState__Fv(void);
extern unsigned int *func_L29_086EF8(unsigned int *data, int texture, int textureId, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time);
extern unsigned int *func_L29_086810(unsigned int *data, int texture, int textureId, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time);
extern unsigned int *func_L29_087BA0(unsigned int *data, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time, unsigned int alpha);
extern unsigned int *func_L29_087590(unsigned int *data, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time, unsigned char plain);
extern unsigned int *func_L29_0881D0(unsigned int *data, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time);

static __inline__ int FloatToFixed(float t)
{
    int i;

    if (t == 1.0f) {
        return 0x800;
    }
    if (t == 0.0f) {
        return 0;
    }
    i = (int)t;
    return ((int)((t - (float)i) * 2047.0f)) | (i << 11);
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

static __inline__ int SignExtend12(unsigned int value)
{
    unsigned int low = value & 0xFFF;
    int result;

    if (value & 0x800) {
        result = low | 0xFFFFF000;
    } else {
        result = low;
    }
    return result;
}

static __inline__ unsigned int ModulateColor(unsigned int color, unsigned int tint)
{
    unsigned int a = (((color >> 24) * ((tint >> 24) + 1)) >> 8);
    unsigned int b = (((color >> 16 & 0xFF) * ((tint >> 16 & 0xFF) + 1)) >> 8);
    unsigned int g = (((color >> 8 & 0xFF) * ((tint >> 8 & 0xFF) + 1)) >> 8);
    unsigned int r = (((color & 0xFF) * ((tint & 0xFF) + 1)) >> 8);
    unsigned int result = a << 24;
    result |= b << 16;
    result |= g << 8;
    result |= r;
    return result;
}

static __inline__ void SetRgba(APERGBA *out, unsigned int color)
{
    out->c[0] = color;
    out->c[1] = color >> 8;
    out->c[2] = color >> 16;
    out->c[3] = color >> 24;
}

static __inline__ void SetHackColor(DrawObjManager *mgr, unsigned int color)
{
    SetRgba(&mgr->hackColor, color);
    mgr->useHackColor = 1;
}

static __inline__ void DrawBox(unsigned int *data, unsigned int color, float time)
{
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;

    HUD_ParseBoundingBox__FPUiPiN31f(data, &left, &top, &right, &bottom, time);
    HUD_DrawRectangleSimpleArea__FssssUi(left, top, right, bottom, color);
}

void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time)
{
    unsigned int *data;
    unsigned int *textures;
    unsigned int count;
    unsigned int skip;
    unsigned int nWidgets;
    unsigned int hasNames;
    unsigned int type;
    int fixTime;
    int fixScaleX;
    int fixScaleY;
    int fixCos;
    int fixSin;
    int modulate;
    int useColor;
    int useAlpha;
    unsigned int i;

    if (!(color & 0xFF000000)) {
        return;
    }
    if (widget == 0xFFFFFFFF) {
        return;
    }
    if (D_L29_0026EFA4 == 0) {
        return;
    }
    data = D_L29_0026EFA4;
    data++;
    hasNames = *data & 1;
    D_L29_0026EF8A = hasNames;
    if (HUD_DebugWidgetId != -1) {
        widget = HUD_DebugWidgetId;
    }
    if (!(*data & 2)) {
        return;
    }
    data += 3;
    SKIP_NAME(data);
    skip = *data++;
    data += skip;
    SKIP_NAME(data);
    nWidgets = *data++;
    if (widget >= nWidgets) {
        return;
    }
    textures = data + nWidgets;
    data = (unsigned int *)data[widget];
    SKIP_NAME(textures);
    SKIP_NAME(data);
    count = *data++;
    type = count >> 29;
    if (!(count & 0x10000000)) {
        return;
    }
    count &= 0x0FFFFFFF;
    if (type == 2) {
        DrawBox(data, color, time);
        return;
    }
    if (type == 3) {
        if (D_L29_0026EF8A) {
            data += 2;
        }
        if (mode & 1) {
            data++;
        } else {
            x = SignExtend12(*data >> 16);
            y = SignExtend12(*data++);
        }
        SKIP_NAME(data);
        HUD_DrawWidget3d__FUiUciifffUif(*data, mode | 1, x, y, scaleX, scaleY, angle, color, time);
        return;
    }
    HUD_SetGuWidgetRenderState__Fv();
    fixTime = time == 0.0f ? 0 : FloatToFixed(time);
    fixScaleX = FloatToFixed(scaleX);
    fixScaleY = FloatToFixed(scaleY);
    fixCos = angle == 0.0f ? 0x800 : FloatToFixed(FastCos(angle));
    fixSin = angle == 0.0f ? 0 : FloatToFixed(FastSin(angle));
    SKIP_NAME(data);
    if (mode & 1) {
        data++;
    } else {
        x = SignExtend12(*data >> 16);
        y = SignExtend12(*data++);
    }
    modulate = !(mode & 2);
    useColor = mode & 4;
    useAlpha = mode & 8;
    for (i = 0; i < count; i++) {
        unsigned int size;
        unsigned int info;
        unsigned int nVerts;
        unsigned int texture;
        unsigned int tinted;
        unsigned int colored;

        SKIP_NAME(data);
        size = *data++;
        SKIP_NAME(data);
        info = *data++;
        nVerts = info & 0x00FFFFFF;
        texture = (info >> 25) & 0x3F;
        colored = info & 0x80000000;
        tinted = info & 0x01000000;
        if (tinted && useColor) {
            if (useAlpha) {
                SetHackColor(_14DrawObjManager$s_singletonInstance.instance, ModulateColor(*data, color));
            } else {
                SetHackColor(_14DrawObjManager$s_singletonInstance.instance, D_L29_0026EF74);
            }
        } else if (!colored) {
            SKIP_NAME(data);
            if (modulate) {
                SetHackColor(_14DrawObjManager$s_singletonInstance.instance, ModulateColor(*data, color));
            } else {
                SetHackColor(_14DrawObjManager$s_singletonInstance.instance, color);
            }
            data++;
        }
        if (texture != 0) {
            unsigned int *entry = (unsigned int *)textures[texture];
            unsigned int id;

            SKIP_NAME(entry);
            id = *entry++;
            SKIP_NAME(entry);
            if (colored) {
                func_L29_086810(data, (int)entry, id, nVerts, x, y, fixScaleX, fixScaleY, fixCos, fixSin, fixTime);
            } else {
                func_L29_086EF8(data, (int)entry, id, nVerts, x, y, fixScaleX, fixScaleY, fixCos, fixSin, fixTime);
            }
            data += size >> 2;
        } else {
            if (tinted && useColor) {
                if (useAlpha) {
                    func_L29_087BA0(data, nVerts, x, y, fixScaleX, fixScaleY, fixCos, fixSin, fixTime, color & 0xFF000000);
                } else {
                    func_L29_087590(data, nVerts, x, y, fixScaleX, fixScaleY, fixCos, fixSin, fixTime, 1);
                }
            } else if (colored) {
                if (useAlpha) {
                    func_L29_087BA0(data, nVerts, x, y, fixScaleX, fixScaleY, fixCos, fixSin, fixTime, color & 0xFF000000);
                } else {
                    func_L29_087590(data, nVerts, x, y, fixScaleX, fixScaleY, fixCos, fixSin, fixTime, 0);
                }
            } else {
                func_L29_0881D0(data, nVerts, x, y, fixScaleX, fixScaleY, fixCos, fixSin, fixTime);
            }
            data += size >> 2;
        }
    }
}
