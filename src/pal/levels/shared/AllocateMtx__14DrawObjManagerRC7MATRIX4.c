/* AllocateMtx__14DrawObjManagerRC7MATRIX4 -- 908 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Copies the 4x3 part of a 4x4 matrix into the matrix pool and returns its index. The identity
 * matrix, or a full pool, gives index zero, which always holds the identity.
 *
 * Adapted from rac-sac-decomp src/levels/shared/AllocateMtx__14DrawObjManagerRC8MATRIX43_L03.c.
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
    DrawVert vert[0x1400];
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
    DrawObjFX fx[2][16];                    /* 0x3B918 */
    short nFX[2];                           /* 0x3BC18 */
    char *fxStart[2];                       /* 0x3BC1C */
    char *fxEnd[2];                         /* 0x3BC24 */
    char *fxCur[2];                         /* 0x3BC2C */
    char *extraStart;                       /* 0x3BC34 */
    char *extraEnd;                         /* 0x3BC38 */
    char *extraCur;                         /* 0x3BC3C */
    signed char fxFrame;                    /* 0x3BC40 */
    BinMap fxOrder;                         /* 0x3BC44 */
    unsigned char fxHold;                   /* 0x3BC60 */
    AglTexture *fxMaterial[2];              /* 0x3BC64 */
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

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

/* A row of a 4x4 matrix seen as plain floats. */
typedef struct FRow { float x, y, z, w; } FRow;

typedef struct MATRIX4 {
    FRow row[4];
} MATRIX4;

extern const MATRIX43 g_identityMatrix43;

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 { unsigned char value; } Bool8;

static __inline__ unsigned char NearlyEqual(float a, float b, float eps)
{
    if (!(__builtin_fabsf(a - b) <= eps)) {
        return 0;
    }
    return 1;
}

static __inline__ unsigned char SameVec(const VEC3 *b, const VEC3 *a)
{
    Bool8 same;
    float eps = 1e-5f;

    same.value = 0;
    if (NearlyEqual(a->x, b->x, eps) && NearlyEqual(a->y, b->y, eps) && NearlyEqual(a->z, b->z, eps)) {
        same.value = 1;
    }
    return same.value;
}

static __inline__ void SetRow(FRow *dst, const VEC3 *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void SetMtx(AMtx *dst, const MATRIX4 *m)
{
    SetRow((FRow *)&dst->row[0], (const VEC3 *)&m->row[0]);
    SetRow((FRow *)&dst->row[1], (const VEC3 *)&m->row[1]);
    SetRow((FRow *)&dst->row[2], (const VEC3 *)&m->row[2]);
    SetRow((FRow *)&dst->row[3], (const VEC3 *)&m->row[3]);
}

static __inline__ unsigned short PushMtx(DrawObjManager *mgr, const MATRIX4 *m)
{
    SetMtx(&mgr->mtx[mgr->nMtx], m);
    return mgr->nMtx++;
}

unsigned short AllocateMtx__14DrawObjManagerRC7MATRIX4(DrawObjManager *self, const MATRIX4 *m)
{
    if (SameVec(&g_identityMatrix43.row[2], (const VEC3 *)&m->row[2]) && SameVec(&g_identityMatrix43.row[3], (const VEC3 *)&m->row[3])
        && SameVec(&g_identityMatrix43.row[1], (const VEC3 *)&m->row[1]) && SameVec(&g_identityMatrix43.row[0], (const VEC3 *)&m->row[0])) {
        return 0;
    }
    if (self->nMtx < 0x200) {
        return PushMtx(self, m);
    }
    return 0;
}
