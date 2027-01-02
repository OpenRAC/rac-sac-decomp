/* GetCurrentStreamTexture__14DrawObjManagerUi -- 424 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Returns the texture shown by a stream slot, or the white texture while the
 * slot is empty; an invalid slot gives the texture of the 2D material.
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

struct ApeAllocator;
typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    void *vtable;                           /* 0x38 */
} ApeFreeList;

/* The deferred texture manager: a free list of textures created on first use. */
typedef struct TextureMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} TextureMgr;

extern TextureMgr *_t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10AglTexture[];
extern const char D_L03_002C1280[];
extern const char D_L03_002C4DB0[];
extern AglTexture *D_L03_003474AC;
extern int D_L03_003474B0;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(ApeFreeList *self);
extern AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(ApeFreeList *self, AglTexture *texture);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

/* The search key of the texture lookup, kept on the stack. */
typedef struct TextureKey { unsigned int hash; char pad_04[0x4]; } TextureKey;

static __inline__ void CreateList(TextureMgr *mgr)
{
    ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_L03_002C1280;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->name = name;
    list->field24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z10AglTexture;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC8, count, 0, 0);
    mgr->list = list;
}

static __inline__ AglTexture *FindInMgr(TextureMgr *mgr, const unsigned int *key)
{
    AglTexture *texture;

    for (texture = GetFirstObject__t12ApeTFreeList1Z10AglTexture(mgr->list); texture != 0;
         texture = GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(mgr->list, texture)) {
        if (texture->hash == *key) {
            return texture;
        }
    }
    return 0;
}

/* The live texture with this hash, or null when it is unknown or unreferenced. */
static __inline__ AglTexture *FindLiveTexture(const unsigned int *key)
{
    TextureMgr *mgr;
    AglTexture *texture;

    if (*key == 0) {
        return 0;
    }
    mgr = _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
    if (mgr->list == 0) {
        CreateList(mgr);
    }
    texture = FindInMgr(mgr, key);
    if (texture != 0) {
        texture = texture->refCount > 0 ? texture : 0;
    }
    return texture;
}

static __inline__ AglTexture *FindLiveTextureByHash(unsigned int hash)
{
    TextureKey key;

    key.hash = hash;
    return FindLiveTexture(&key.hash);
}

static __inline__ AglTexture *FindLiveTextureByName(const char *name)
{
    return FindLiveTextureByHash(GenerateHash32__7ApeHashPCc(name));
}

/* The white texture, looked up once. */
static __inline__ AglTexture *WhiteTexture(void)
{
    if (!D_L03_003474B0) {
        D_L03_003474AC = FindLiveTextureByName(D_L03_002C4DB0);
        D_L03_003474B0 = 1;
    }
    return D_L03_003474AC;
}

AglTexture *GetCurrentStreamTexture__14DrawObjManagerUi(DrawObjManager *self, unsigned int slot)
{
    if (slot >= 2) {
        return (AglTexture *)self->material2D->id;
    }
    if (self->stream[slot].texture != 0) {
        return self->stream[slot].texture;
    }
    return WhiteTexture();
}
