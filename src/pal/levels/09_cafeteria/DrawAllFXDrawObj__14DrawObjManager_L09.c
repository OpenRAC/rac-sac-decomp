/* DrawAllFXDrawObj__14DrawObjManager -- 2564 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the effects objects of both frames: sorts the objects of a frame by
 * depth, then queues the material, texture and matrix of each one and its
 * triangles, back to front.
 */

typedef struct { unsigned char r, g, b, a; } APERGBA;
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
    unsigned short nVerts;                           /* 0x14 */
    short pad_16;
    AMtx *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned char colored : 1;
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
    int flags;                              /* 0x14 */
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

/* A packed vertex of an effects mesh, and a triangle of them. */
typedef struct FXVert {
    unsigned short u, v;                    /* 0x00: 1/2048 of the texture */
    unsigned short color;                   /* 0x04: 4 bits each of A, B, G, R */
    unsigned short pad_06[3];
    VEC3 pos;                               /* 0x0C */
} FXVert;

typedef struct FXTri {
    FXVert vert[3];                         /* 0x00 */
} FXTri;

/* One object of the effects pass: a list of vertices drawn back to front. */
typedef struct DrawObjFX {
    unsigned short count;                   /* 0x00 */
    FXTri *tris;                            /* 0x04 */
    int texture;                            /* 0x08 */
    int depth;                              /* 0x0C */
    unsigned short *order;                  /* 0x10 */
    AMtx *mtx;                              /* 0x14 */
} DrawObjFX;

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
    AglTexture *m0C;
    AglTexture *m10;
    AglTexture *m14;
    AglTexture *m18;
    AglTexture *hackMaterial2D;             /* +0x1C */
    AglTexture *plainMaterial;              /* +0x20 */
    AglTexture *m24;
    AglTexture *m28;
    BinMap textures;
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    /* The levels with the effects pass keep two frames of it. */
    DrawObjFX fx[2][16];                    /* 0x43918 */
    short nFX[2];                           /* 0x43C18 */
    char *fxStart[2];                       /* 0x43C1C */
    char *fxEnd[2];                         /* 0x43C24 */
    char *fxCur[2];                         /* 0x43C2C */
    char *extraStart;                       /* 0x43C34 */
    char *extraEnd;                         /* 0x43C38 */
    char *extraCur;                         /* 0x43C3C */
    signed char fxFrame;                    /* 0x43C40 */
    BinMap fxOrder;                         /* 0x43C44 */
    unsigned char fxHold;                   /* 0x43C60 */
    AglTexture *fxMaterial[2];              /* 0x43C64 */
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

typedef struct MapEntry {
    int key;                                /* 0x00 */
    int value;                              /* 0x04 */
} MapEntry;

/* A vertex of the command buffer. */
typedef struct PrimVert {
    VEC3 pos;                               /* 0x00 */
    APERGBA color;                          /* 0x0C */
    AVec2 uv;                               /* 0x10 */
} PrimVert;

/* The writer returned by BeginVertices. */
typedef struct AglPrimVertices {
    PrimVert *vertices;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short used;                    /* 0x06 */
} AglPrimVertices;

typedef struct AglPrimCmndBuf AglPrimCmndBuf;

typedef struct AglPrimMgrBuf {
    AglPrimCmndBuf *current;                /* 0x00 */
} AglPrimMgrBuf;

extern AglPrimMgrBuf _10AglPrimMgr$s_pCmndBuf;

extern void Add__t10ApeTBinMap2ZiZiRCii(BinMap *map, const int *key, int value);
extern void Sort__t10ApeTBinMap2ZiZi(BinMap *map);
extern AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int index);
extern void AddMaterial__14AglPrimCmndBufP11AglMaterial(AglPrimCmndBuf *self, AglTexture *material);
extern void AddTexture__14AglPrimCmndBufP10AglTexture(AglPrimCmndBuf *self, AglTexture *texture);
extern void AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(AglPrimCmndBuf *self, const AMtx *mtx);
extern AglPrimVertices *BeginVertices__14AglPrimCmndBuf11AgxPrimTypei(AglPrimVertices *result, AglPrimCmndBuf *self, int type, int count);
extern void EndVertices__14AglPrimCmndBuf(AglPrimCmndBuf *self);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static __inline__ void ClearMap(BinMap *map) { map->count = 0; }
static __inline__ int MapCount(const BinMap *map) { return map->count; }
static __inline__ int MapValue(const BinMap *map, int i) { return ((MapEntry *)map->data)[i].value; }

/* Limits a value to a range. */
static __inline__ float Clamp(float x, float lo, float hi)
{
    return MAX(MIN(x, hi), lo);
}

/* Widens a 4 bit channel. */
static __inline__ float Channel(int bits)
{
    return Clamp(bits * 0.0625f * 255.0f, 0.0f, 255.0f);
}

static __inline__ void UnpackColor(APERGBA *out, const FXVert *v)
{
    out->a = Channel(v->color >> 12) * 255.0f;
    out->r = Channel(v->color & 0xF) * 255.0f;
    out->b = Channel((v->color & 0xF00) >> 8) * 255.0f;
    out->g = Channel((v->color & 0xF0) >> 4) * 255.0f;
}

static __inline__ void SetPosition(AglPrimVertices *out, float x, float y, float z)
{
    out->vertices->pos.x = x;
    out->vertices->pos.y = y;
    out->vertices->pos.z = z;
}

static __inline__ void SetTexCoord(AglPrimVertices *out, float u, float v)
{
    out->vertices->uv.x = u;
    out->vertices->uv.y = v;
}

static __inline__ void CopyColor(APERGBA *dst, const APERGBA *src)
{
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
    dst->a = src->a;
}

static __inline__ void SetColor(AglPrimVertices *out, const APERGBA *color)
{
    CopyColor(&out->vertices->color, color);
}

static __inline__ void NextVertex(AglPrimVertices *out)
{
    out->vertices++;
    out->used++;
}

void DrawAllFXDrawObj__14DrawObjManager(DrawObjManager *self)
{
    short frame;

    for (frame = 0; frame < 2; frame++) {
        int count = self->nFX[frame];

        if (count != 0) {
            DrawObjFX *fx = self->fx[frame];
            int i;
            int j;

            ClearMap(&self->materials);
            for (i = 0; i < count; i++) {
                Add__t10ApeTBinMap2ZiZiRCii(&self->materials, &fx[i].depth, i);
            }
            Sort__t10ApeTBinMap2ZiZi(&self->materials);
            for (j = 0; j < MapCount(&self->materials); j++) {
                DrawObjFX *obj = &fx[MapValue(&self->materials, j)];

                if (obj->tris != 0 && obj->order != 0) {
                    AglPrimCmndBuf *buf = _10AglPrimMgr$s_pCmndBuf.current;
                    AglTexture *texture = obj->texture != -1 ? GetTextureID__14DrawObjManagerUi(obj->texture) : 0;
                    AglPrimVertices out;
                    APERGBA color;
                    unsigned short n;
                    unsigned int k;

                    if (texture != 0) {
                        AddMaterial__14AglPrimCmndBufP11AglMaterial(buf, self->fxMaterial[1]);
                        AddTexture__14AglPrimCmndBufP10AglTexture(buf, texture);
                    } else {
                        AddMaterial__14AglPrimCmndBufP11AglMaterial(buf, self->fxMaterial[0]);
                    }
                    AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(buf, obj->mtx);
                    n = obj->count > 0x60 ? 0x60 : obj->count;
                    BeginVertices__14AglPrimCmndBuf11AgxPrimTypei(&out, buf, 3, n * 3);
                    for (k = 0; k < n; k++) {
                        int tri = obj->order[k];

                        {
                            const FXVert *v = &obj->tris[tri].vert[0];

                            SetPosition(&out, v->pos.x, v->pos.y, v->pos.z);
                            SetTexCoord(&out, v->u * 0.000488280988f, v->v * 0.000488280988f);
                            UnpackColor(&color, v);
                            SetColor(&out, &color);
                            NextVertex(&out);
                        }
                        {
                            const FXVert *v = &obj->tris[tri].vert[1];

                            SetPosition(&out, v->pos.x, v->pos.y, v->pos.z);
                            SetTexCoord(&out, v->u * 0.000488280988f, v->v * 0.000488280988f);
                            UnpackColor(&color, v);
                            SetColor(&out, &color);
                            NextVertex(&out);
                        }
                        {
                            const FXVert *v = &obj->tris[tri].vert[2];

                            SetPosition(&out, v->pos.x, v->pos.y, v->pos.z);
                            SetTexCoord(&out, v->u * 0.000488280988f, v->v * 0.000488280988f);
                            UnpackColor(&color, v);
                            SetColor(&out, &color);
                            NextVertex(&out);
                        }
                    }
                    EndVertices__14AglPrimCmndBuf(buf);
                }
            }
        }
    }
}
