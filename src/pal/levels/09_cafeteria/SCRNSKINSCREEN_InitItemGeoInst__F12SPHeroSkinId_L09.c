/* SCRNSKINSCREEN_InitItemGeoInst__F12SPHeroSkinId -- 1348 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows a hero skin on the skin screen: finds the geometry of the skin, or
 * streams its world in when it is not loaded, creates the instance with its
 * animation compositor and starts the idle animation of the current page.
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

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                      /* 0x60 */
} ApeGeomDef;

/* Object table of the engine: 0x18 returns the object's name. */
typedef struct NameVtbl {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short nameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} NameVtbl;

typedef struct GeomInst {
    char pad_00[0xC];
    NameVtbl *vtbl;                         /* 0x0C */
    char pad_10[0xBC];
    ApeGeomDef *def;                        /* 0xCC */
    char pad_D0[0x60];
    unsigned long long flags;               /* 0x130 */
} GeomInst;

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    void *field34;                          /* 0x34 */
    void *vtable;                           /* 0x38 */
} ApeFreeList;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} ApeTWorldMgr;

extern ApeTWorldMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern unsigned char D_L09_002C7730[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(ApeFreeList *self, ApeGeomDef *def);
extern GeomInst *Create__18ApeGeomInstanceMgrP10ApeGeomDef(ApeGeomDef *def);

/* Finds a loaded geometry definition by the hash of its name. */
static __inline__ ApeGeomDef *FindInWorldMgr(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        unsigned int hash = *key;

        if (def->hash == hash) {
            return def;
        }
    }
    return 0;
}

static __inline__ ApeGeomDef *FindGeomDefByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        void *name = D_L09_002C7730;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->field34 = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z10ApeGeomDef;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
        mgr->list = list;
    }
    return FindInWorldMgr(mgr, key);
}

/* Sorted map from hash to pointer, with the last probed index. */
typedef struct MapEntry {
    unsigned int key;                       /* 0x00 */
    void *value;                            /* 0x04 */
} MapEntry;

typedef struct HashMap {
    char pad_00[0x10];
    MapEntry *items;                        /* 0x10 */
    int flags;                              /* 0x14 */
    int f18;                                /* 0x18 */
    int current;                            /* 0x1C */
} HashMap;

typedef struct AnimLibrary {
    int f00;                                /* 0x00 */
    HashMap anims;                          /* 0x04 */
} AnimLibrary;

typedef struct UpdateSlot {
    short delta;                            /* 0x00 */
    short index;
    void (*call)(void *self, float dt);     /* 0x04 */
} UpdateSlot;

typedef struct UpdateVtbl {
    char pad_00[0x38];
    UpdateSlot update;                      /* 0x38 */
} UpdateVtbl;

typedef struct Compositor {
    char pad_00[0x24];
    UpdateVtbl *vtbl;                       /* 0x24 */
    char pad_28[0x9D];
    unsigned char enabled;                  /* 0xC5 */
} Compositor;

typedef struct ApeTime { int f00; float dt; } ApeTime;
extern ApeTime *Inst__3Ape(void);

static __inline__ DrawObjManager *DrawMgr(void)
{
    return _14DrawObjManager$s_singletonInstance.instance;
}

typedef struct GeomKey {
    unsigned int hash;                      /* 0x00 */
    char pad_04[4];
} GeomKey;

extern void SCRNSKINSCREEN_ReleaseItemGeoInst__Fb(int unload);
extern const char *HEROSKIN_GetPlayerSkinName__F12SPHeroSkinId(int skin);
extern char *HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc(int skin, char *name);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void *BeginLoad__8ApeWorldUi(unsigned int slot);
extern int Load__8ApeWorldPCcb(void *world, const char *path, int async);
extern void EndLoad__8ApeWorld(void *world);
extern void Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern Compositor *CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(GeomInst *inst, unsigned int count);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern char *PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, int endState);
extern HashMap _19ApeAnimationLibrary$m_library;
extern int G_levelId;
extern void *D_L09_0028B670;
extern Compositor *D_L09_0028C864;
extern char *D_L09_0028C86C;
extern short D_L09_0028C868;
extern int D_L09_0028C848;
extern const char D_L09_002C7780[];
extern const char D_L09_002C7790[];
extern const char D_L09_002C7878[];

static __inline__ ApeGeomDef *FindGeomDef(unsigned int hash)
{
    GeomKey key;

    key.hash = hash;
    return FindGeomDefByKey(&key.hash);
}

static __inline__ unsigned char SelectLibrary(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ unsigned char SelectAnim(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ int HasText(const char *text)
{
    return text != 0 && *text != 0;
}

static __inline__ void *FindAnim(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->current);
    void *entry;

    if (index == -1) {
        entry = 0;
    } else {
        map->current = index;
        entry = map->items[index].value;
    }
    return entry;
}

static __inline__ int HasLibrary(unsigned int hash)
{
    return SelectLibrary(&_19ApeAnimationLibrary$m_library, &hash);
}

static __inline__ void *GetAnim(AnimLibrary *library, unsigned int id)
{
    if (!SelectAnim(&library->anims, &id)) {
        return 0;
    }
    return FindAnim(&library->anims, &id);
}

static __inline__ void UpdateCompositor(Compositor *self)
{
    UpdateSlot *slot = &self->vtbl->update;

    slot->call((char *)self + slot->delta, Inst__3Ape()->dt);
}

static __inline__ void SetEnabled(Compositor *self, int enabled)
{
    self->enabled = enabled;
}

static __inline__ const char *InstName(GeomInst *inst)
{
    return inst->vtbl->getName((char *)inst + inst->vtbl->nameDelta);
}

void SCRNSKINSCREEN_InitItemGeoInst__F12SPHeroSkinId(int skin)
{
    unsigned int hash;
    ApeGeomDef *def;
    unsigned int library;

    if (skin == 0) {
        return;
    }
    hash = GenerateHash32__7ApeHashPCc(HEROSKIN_GetPlayerSkinName__F12SPHeroSkinId(skin));
    if (((GeomInst *)_14DrawObjManager$s_singletonInstance.instance->hackInst[0]) != 0 && ((GeomInst *)_14DrawObjManager$s_singletonInstance.instance->hackInst[0])->def->hash == hash) {
        return;
    }
    def = FindGeomDef(hash);
    if (def == 0) {
        char name[0x40];
        char path[0x40];

        SCRNSKINSCREEN_ReleaseItemGeoInst__Fb(1);
        HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc(skin, name);
        if (HasText(name)) {
            D_L09_0028B670 = BeginLoad__8ApeWorldUi(2);
            Snprintf__9ApeStringPciPCce(path, sizeof(path), D_L09_002C7780, name);
            if (Load__8ApeWorldPCcb(D_L09_0028B670, path, 0) == 0) {
                Snprintf__9ApeStringPciPCce(path, sizeof(path), D_L09_002C7790, name);
                Load__8ApeWorldPCcb(D_L09_0028B670, path, 0);
            }
            EndLoad__8ApeWorld(D_L09_0028B670);
            def = FindGeomDef(hash);
        }
        if (def == 0) {
            return;
        }
    }
    SCRNSKINSCREEN_ReleaseItemGeoInst__Fb(0);
    DrawMgr()->hackInst[0] = (AglTexture *)Create__18ApeGeomInstanceMgrP10ApeGeomDef(def);
    ((GeomInst *)_14DrawObjManager$s_singletonInstance.instance->hackInst[0])->flags &= ~(1ULL << 49);
    D_L09_0028C864 = CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(((GeomInst *)_14DrawObjManager$s_singletonInstance.instance->hackInst[0]), 3);
    if (D_L09_0028C864 == 0) {
        Warn__6ApeLogPCce(Make__9ApeStringPCce(D_L09_002C7878, InstName(((GeomInst *)_14DrawObjManager$s_singletonInstance.instance->hackInst[0]))));
    } else {
        UpdateCompositor(D_L09_0028C864);
    }
    SetEnabled(D_L09_0028C864, 1);
    if (D_L09_0028C848 == 0) {
        library = 0x03D3B0B5;
    } else if (D_L09_0028C848 == 2 || D_L09_0028C848 == 3) {
        library = G_levelId != 5 ? 0x049DFA54 : 0xFEE4F0D2;
    } else if (D_L09_0028C848 == 1) {
        library = 0xE98B8973;
    } else {
        library = GenerateHash32__7ApeHashPCc(InstName(((GeomInst *)_14DrawObjManager$s_singletonInstance.instance->hackInst[0])));
    }
    if (HasLibrary(library)) {
        AnimLibrary *anims = GetAnimationLibrary__19ApeAnimationLibraryUi(library);

        if (anims != 0) {
            void *anim = GetAnim(anims, 0);

            if (anim != 0) {
                char *node = PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(D_L09_0028C864, 0, anim, 1);

                D_L09_0028C86C = node != 0 ? node - 4 : 0;
            }
        }
    }
    D_L09_0028C868 = 0;
}
