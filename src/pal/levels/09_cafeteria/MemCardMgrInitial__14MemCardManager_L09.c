/* MemCardMgrInitial__14MemCardManager -- 784 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the memory card manager: loads the memory card drivers, finds the two
 * textures of the save menu (or the default material's one), reads the state of
 * the cards and takes over the save slot given by the launcher.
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
    DrawVert vert[0x1800];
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

/* The free list behind the texture allocator. */
typedef struct ApeFreeList {
    char lists[3][0xC];                     /* 0x00 */
    int blocks;                             /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const void *vtbl;                       /* 0x38 */
} ApeFreeList;

typedef struct TextureHash { unsigned int value; } TextureHash;

typedef struct TextureMgr {
    ApeFreeList *list;                      /* 0x00 */
    void *allocator;                        /* 0x04 */
} TextureMgr;

typedef struct TextureMgrRef { TextureMgr *instance; } TextureMgrRef;
extern TextureMgrRef _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern const char _vt$11ApeFreeList[];
extern const char _vt$t12ApeTFreeList1Z10AglTexture[];
extern const char D_L09_002BF500[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Reset__8ApeLList(void *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, unsigned int count, unsigned int size, void *allocator, int fixed);
extern AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(ApeFreeList *list);
extern AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(ApeFreeList *list, AglTexture *t);

static __inline__ void InitList(ApeFreeList *list, const char *name, void *allocator)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(list->lists[0]);
    Reset__8ApeLList(list->lists[1]);
    Reset__8ApeLList(list->lists[2]);
    list->name = name;
    list->blocks = 0;
    list->vtbl = _vt$t12ApeTFreeList1Z10AglTexture;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 200, (unsigned int)allocator, 0, 0);
}

static __inline__ ApeFreeList *GetList(TextureMgr *mgr)
{
    if (mgr->list == 0) {
        ApeFreeList *list = (ApeFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 0x10);
        InitList(list, D_L09_002BF500, mgr->allocator);
        mgr->list = list;
    }
    return mgr->list;
}

static __inline__ AglTexture *FindTexture(TextureMgr *mgr, const TextureHash *hash)
{
    AglTexture *t;

    for (t = GetFirstObject__t12ApeTFreeList1Z10AglTexture(GetList(mgr)); t != 0;
         t = GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(mgr->list, t)) {
        if (t->hash == hash->value) {
            return t;
        }
    }
    return 0;
}

static __inline__ AglTexture *GetLoadedTexture(const TextureHash *hash)
{
    AglTexture *t = FindTexture(_t15AglTDeferredMgr1Z10AglTexture$s_pInst.instance, hash);

    if (t != 0) {
        t = t->refCount > 0 ? t : 0;
    }
    return t;
}

typedef struct MCEntry {
    unsigned char b0;
    int w4, w8, wC;
} MCEntry;

typedef struct MemCardManager {
    char card[2][0x10];                     /* 0x00 */
    unsigned char b20, b21;
    char pad_22[2];
    MCEntry entry[4];                       /* 0x24 */
    char pad_64[0x70];
    int fileId[3];                          /* 0xD4 */
    unsigned char bE0;
    char pad_E1[0x233];
    int w314;
    int w318;
    unsigned char b31C;
    char baseName[0x23];                    /* 0x31D */
    int w340;
    char pad_344[0x7C];
    int w3C0, w3C4;
    char pad_3C8[0x200];
    int w5C8;
    unsigned char b5CC, b5CD;
    char pad_5CE[0x102];
    unsigned char b6D0;
    AglTexture *background;                 /* 0x6D4 */
    AglTexture *panel;                      /* 0x6D8 */
    int gameMode;                           /* 0x6DC */
    int slot;                               /* 0x6E0 */
    int w6E4, w6E8, w6EC, w6F0;
    char states[0x24];                      /* 0x6F4 */
    int w718, w71C, w720;
    unsigned char b724, b725;
} MemCardManager;

typedef struct IntRef { int value; } IntRef;

typedef struct McpGlobals {
    char pad_00000[0x18000];
    char pad_18000[0x1EBC];
    union {
        unsigned short half;
        int word;
    } saveSlot;                             /* 0x19EBC */
} McpGlobals;

extern McpGlobals g_McpGlobals;
extern const char D_L09_002C31D8[];
extern const char D_L09_002C31E8[];
extern const char D_L09_002C31F8[];
extern int apePs2LoadIrx__FPCciT0(const char *name, int argc, const char *argv);
extern int sceMcInit(void);
extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern void UpdateMCStatus__14MemCardManagerb(MemCardManager *self, int now);
extern IntRef _14MemCardManager$s_SAVE_MENU_TITLE;
extern IntRef _14MemCardManager$s_LOAD_MENU_TITLE;
extern IntRef _14MemCardManager$s_NEWGAME_MENU_TITLE;

void MemCardMgrInitial__14MemCardManager(MemCardManager *self)
{
    TextureHash hash;
    unsigned int saved;
    int slot;

    apePs2LoadIrx__FPCciT0(D_L09_002C31D8, 0, 0);
    apePs2LoadIrx__FPCciT0(D_L09_002C31E8, 0, 0);
    if (sceMcInit() != 0) {
        Printf__6ApeLogPCce(D_L09_002C31F8);
        return;
    }
    hash.value = 0xA1800D55;
    self->background = GetLoadedTexture(&hash);
    if (self->background == 0) {
        self->background = (AglTexture *)_14DrawObjManager$s_singletonInstance.instance->material2D->id;
    }
    hash.value = 0x1B59AAA8;
    self->panel = GetLoadedTexture(&hash);
    UpdateMCStatus__14MemCardManagerb(self, 1);
    saved = g_McpGlobals.saveSlot.half;
    slot = saved - 1;
    if (saved > 4) {
        self->slot = -1;
    } else {
        if (slot != -1) {
            self->b725 = 0;
        }
        self->slot = slot;
    }
    _14MemCardManager$s_SAVE_MENU_TITLE.value = 0;
    _14MemCardManager$s_LOAD_MENU_TITLE.value = 0;
    _14MemCardManager$s_NEWGAME_MENU_TITLE.value = 0;
    g_McpGlobals.saveSlot.word = g_McpGlobals.saveSlot.half << 16;
}
