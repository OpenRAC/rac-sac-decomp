/* _$_14DrawObjManager -- 1240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Destroys the draw manager: releases the materials, the textures and the
 * buffers, resets the frame state and unregisters the two maps.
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

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

static __inline__ void ReleaseTexture(AglTexture *t)
{
    t->vtbl->release((char *)t + t->vtbl->relDelta);
}

typedef struct MapEntry {
    int key;                                /* 0x00 */
    int value;                              /* 0x04 */
} MapEntry;

static __inline__ void ClearMap(BinMap *map) { map->count = 0; }
static __inline__ int MapCount(const BinMap *map) { return map->count; }
extern void BucketFree__6ApeMemPvUi(void *ptr, unsigned int size);
extern void Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(BinMap *map);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

static __inline__ void ResetStreamEntry(DrawObjManager *mgr, int i)
{
    mgr->stream[i].id = -1;
    mgr->stream[i].texture = 0;
    mgr->streamTable[i].names = 0;
    mgr->streamTable[i].count = 0;
}

static __inline__ int OtherFrame(const DrawObjManager *mgr) { return mgr->fxFrame == 0; }

/* Raises the hold counter while the frame has effects, lowers it otherwise,
   then empties the current effects list and switches to the other frame. */
static __inline__ void NextFXFrame(DrawObjManager *mgr)
{
    if (mgr->nFX[OtherFrame(mgr)] > 0 && mgr->fxHold < 0xFF) {
        mgr->fxHold++;
    } else if (mgr->fxHold != 0) {
        mgr->fxHold--;
    }
    mgr->extraCur = mgr->extraStart;
    mgr->nFX[OtherFrame(mgr)] = 0;
    mgr->fxCur[OtherFrame(mgr)] = mgr->fxStart[OtherFrame(mgr)];
    if (mgr->fxFrame == 0) {
        mgr->fxFrame = 1;
    } else {
        mgr->fxFrame = 0;
    }
}

/* Empties every per-frame list. */
static __inline__ void ResetFrame(DrawObjManager *mgr)
{
    mgr->nVert = 0;
    mgr->nMtx = 1;
    mgr->n2D = 0;
    mgr->n3D = 0;
    mgr->nMesh = 0;
    ClearMap(&mgr->materials);
    mgr->hackLayer = 0x1E;
    mgr->meshCur = mgr->meshStart;
    mgr->meshTop = mgr->meshEnd;
    mgr->useHackLayer = 0;
    mgr->vignette = 0;
    mgr->nScissor = 0;
    mgr->nScissored = 0;
    mgr->scissorOn = 0;
    NextFXFrame(mgr);
    mgr->wF0 = 0;
    mgr->dropObjs = 0;
}

static __inline__ void DestroyMap(BinMap *map)
{
    unsigned int size = map->capacity * sizeof(MapEntry);

    if (map->data != 0) {
        BucketFree__6ApeMemPvUi(map->data, size);
        map->data = 0;
    }
    Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(map);
}

static __inline__ AglTexture *MapTexture(const BinMap *map, unsigned int i) { return ((StreamTxt *)map->data)[i].texture; }

void _$_14DrawObjManager(DrawObjManager *self, int flags)
{
    int i;
    unsigned int k;

    _14DrawObjManager$s_singletonInstance.instance = 0;
    if (self->defMaterial != 0) {
        ReleaseTexture(self->defMaterial);
        self->defMaterial = 0;
    }
    if (self->material2D != 0) {
        ReleaseTexture(self->material2D);
        self->material2D = 0;
    }
    if (self->m0C != 0) {
        ReleaseTexture(self->m0C);
        self->m0C = 0;
    }
    if (self->m10 != 0) {
        ReleaseTexture(self->m10);
        self->m10 = 0;
    }
    if (self->m14 != 0) {
        ReleaseTexture(self->m14);
        self->m14 = 0;
    }
    if (self->m18 != 0) {
        ReleaseTexture(self->m18);
        self->m18 = 0;
    }
    if (self->hackMaterial2D != 0) {
        ReleaseTexture(self->hackMaterial2D);
        self->hackMaterial2D = 0;
    }
    if (self->plainMaterial != 0) {
        ReleaseTexture(self->plainMaterial);
        self->plainMaterial = 0;
    }
    if (self->m24 != 0) {
        ReleaseTexture(self->m24);
        self->m24 = 0;
    }
    if (self->m28 != 0) {
        ReleaseTexture(self->m28);
        self->m28 = 0;
    }
    for (k = 0; k < MapCount(&self->textures); k++) {
        AglTexture *texture = MapTexture(&self->textures, k);

        if (texture != 0) {
            ReleaseTexture(texture);
        }
    }
    ClearMap(&self->textures);
    if (self->meshStart != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->meshStart, 0);
        self->meshStart = 0;
    }
    self->meshEnd = 0;
    self->meshCur = 0;
    self->meshTop = 0;
    if (self->fxStart[0] != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->fxStart[0], 0);
        self->fxStart[0] = 0;
    }
    if (self->fxStart[1] != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->fxStart[1], 0);
        self->fxStart[1] = 0;
    }
    if (self->extraStart != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->extraStart, 0);
        self->extraStart = 0;
    }
    if (self->fxMaterial[0] != 0) {
        ReleaseTexture(self->fxMaterial[0]);
        self->fxMaterial[0] = 0;
    }
    if (self->fxMaterial[1] != 0) {
        ReleaseTexture(self->fxMaterial[1]);
        self->fxMaterial[1] = 0;
    }
    for (i = 0; i < 2u; i++) {
        ResetStreamEntry(self, i);
    }
    ResetFrame(self);
    DestroyMap(&self->fxOrder);
    DestroyMap(&self->textures);
    DestroyMap(&self->materials);
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
