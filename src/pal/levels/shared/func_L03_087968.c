/* func_L03_087968 -- 1768 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws a textured and coloured 2D mesh: every vertex carries integer texture
 * coordinates, a colour and a packed 12-bit position that is scaled, rotated
 * and offset.  A non-zero blend interpolates the positions towards the next
 * key frame, whose colours have red and blue swapped.  Returns the word after
 * the vertices read.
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
typedef unsigned int u32;

typedef struct ScreenPos {
    short x, y, z;
} ScreenPos;

extern u32 g_HudLastRenderState;
extern u32 g_HudLastRenderStateDirty;

/* Set when every vertex of a mesh carries an extra texture word. */
extern unsigned char D_L03_00285C0A;

static __inline__ int Decode12(u32 v)
{
    int r = v & 0xFFF;
    return (v & 0x800) ? r | 0xFFFFF000 : r;
}

static __inline__ int Blend(int a, int b, int t)
{
    return (((b - a) * t) >> 11) + a;
}

/* Fixed point product, 0x800 being one. */
static __inline__ int Scale11(int v, int s)
{
    if (s == 0x800) return v;
    return (v * s) >> 11;
}

static __inline__ void Rotate(ScreenPos *out, int x, int y, int cosA, int sinA)
{
    if (cosA != 0x800 || sinA != 0) {
        out->x = Scale11(x, cosA) - Scale11(y, sinA);
        out->y = Scale11(y, cosA) + Scale11(x, sinA);
    } else {
        out->x = x;
        out->y = y;
    }
}

static __inline__ void ReadXY(u32 **src, ScreenPos *out, int scaleX, int scaleY, int cosA, int sinA)
{
    int x;
    int y;

    x = Decode12(**src >> 16);
    if (scaleX != 0x800) x = (x * scaleX) >> 11;
    y = Decode12(**src);
    (*src)++;
    y = Scale11(y, scaleY);
    Rotate(out, x, y, cosA, sinA);
}

static __inline__ void ReadPos(u32 **src, ScreenPos *out, int dx, int dy, int scaleX, int scaleY, int cosA, int sinA)
{
    ReadXY(src, out, scaleX, scaleY, cosA, sinA);
    out->x += dx;
    out->y += dy;
    out->z = 0;
}

static __inline__ void ReadBlendXY(u32 **src, u32 **next, ScreenPos *out, int blend, int dx, int dy, int scaleX, int scaleY, int cosA, int sinA)
{
    int x;
    int y;

    x = Decode12(**src >> 16);
    x = Scale11(Blend(x, Decode12(**next >> 16), blend), scaleX);
    y = Decode12(**src);
    y = Scale11(Blend(y, Decode12(**next), blend), scaleY);
    (*src)++;
    (*next)++;
    Rotate(out, x, y, cosA, sinA);
    out->x += dx;
    out->y += dy;
    out->z = 0;
}

static __inline__ void ReadBlendPos(u32 **src, u32 **next, ScreenPos *out, int blend, int dx, int dy, int scaleX, int scaleY, int cosA, int sinA)
{
    if (**src & 0x10000000) {
        if (D_L03_00285C0A) (*next)++;
        ReadBlendXY(src, next, out, blend, dx, dy, scaleX, scaleY, cosA, sinA);
    } else {
        ReadPos(src, out, dx, dy, scaleX, scaleY, cosA, sinA);
    }
}

static __inline__ void ScreenBlendOn(void)
{
    _14DrawObjManager$s_singletonInstance.instance->useHackMaterial = 0;
    if (!(g_HudLastRenderStateDirty & 4) || !(g_HudLastRenderState & 4)) {
        g_HudLastRenderStateDirty |= 4;
        g_HudLastRenderState |= 4;
    }
}

static __inline__ void SetPos(DrawVert *v, float x, float y, float z)
{
    float *pos = (float *)&v->pos;

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
}

typedef struct DrawObj2DCreateParams {
    u32 count;
} DrawObj2DCreateParams;

static __inline__ void InitParams(DrawObj2DCreateParams *params, u32 count)
{
    params->count = count;
}

/* The texture coordinates and colour of a vertex, set together. */
typedef struct VertAttr {
    AVec2 uv;
    APERGBA color;
} VertAttr;

#define ATTR(v) ((VertAttr *)&(v)->uv)

static __inline__ void PutU(VertAttr *a, float u) { a->uv.x = u; }

static __inline__ void PutV(VertAttr *a, float v) { a->uv.y = v; }
static __inline__ float NextWord(u32 **src) { return *(*src)++; }

static __inline__ void PutColor(VertAttr *a, u32 color)
{
    a->color.c[0] = color;
    a->color.c[1] = color >> 8;
    a->color.c[2] = color >> 16;
    a->color.c[3] = color >> 24;
}

static __inline__ void PutColorSwapped(VertAttr *a, u32 color)
{
    a->color.c[1] = color >> 8;
    a->color.c[0] = color >> 16;
    a->color.c[2] = color;
    a->color.c[3] = color >> 24;
}

u32 *func_L03_087968(u32 *src, int unused1, int unused2, u32 count, int scaleX, int scaleY, int dx, int dy, int cosA, int sinA, int blend)
{
    ScreenPos p;
    DrawObj2DCreateParams params;
    int index;
    u32 *next;
    int words;
    int prim;
    DrawObj *obj;
    DrawVert *verts;

    ScreenBlendOn();
    prim = 4;
    words = 4;
    if (D_L03_00285C0A) words++;
    next = src + words * count;
    InitParams(&params, count);
    obj = Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, &params);
    if (obj != 0) {
        obj->prim = prim;
        obj->flags.f2 = 0;
        verts = obj->verts;
        if (blend == 0) {
            u32 i;

            for (i = 0; i < count; i++) {
                PutU(ATTR(&verts[i]), NextWord(&src));
                PutV(ATTR(&verts[i]), NextWord(&src));
                PutColor(ATTR(&verts[i]), *src++);
                if (D_L03_00285C0A) src++;
                ReadPos(&src, &p, dx, dy, scaleX, scaleY, cosA, sinA);
                SetPos(&verts[i], p.x, p.y, p.z);
            }
        } else {
            u32 i;

            for (i = 0; i < count; i++) {
                PutU(ATTR(&verts[i]), NextWord(&src));
                PutV(ATTR(&verts[i]), NextWord(&src));
                PutColorSwapped(ATTR(&verts[i]), *src++);
                if (D_L03_00285C0A) src++;
                ReadBlendPos(&src, &next, &p, blend, dx, dy, scaleX, scaleY, cosA, sinA);
                SetPos(&verts[i], p.x, p.y, p.z);
            }
        }
    }
    return src;
}
