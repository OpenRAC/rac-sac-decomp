/* HEROSKIN_GetSinglePlayerSkinMesh__Fv -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the loaded geometry definition of the current single player skin by
 * the hash of its name, and logs whether it was found.
 *
 * Adapted from rac-sac-decomp src/levels/09_cafeteria/SCRNSKINSCREEN_InitItemGeoInst__F12SPHeroSkinId_L09.c.
 */

/* Object table of the engine: 0x18 returns the object's name. */
typedef struct NameVtbl {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short nameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} NameVtbl;

typedef struct ApeGeomDef {
    char pad_00[0xC];
    NameVtbl *vtbl;                         /* 0x0C */
    char pad_10[0x50];
    unsigned int hash;                      /* 0x60 */
} ApeGeomDef;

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

typedef struct GeomKey {
    unsigned int hash;                      /* 0x00 */
    char pad_04[4];
} GeomKey;

extern int D_FE_000F4D4C;
extern const char *D_FE_000F4D58[];
extern unsigned char D_FE_00114FF8[];
extern const char D_FE_00115130[];
extern const char D_FE_00115198[];
extern ApeTWorldMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(ApeFreeList *self, ApeGeomDef *def);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Warn__6ApeLogPCce(const char *format, ...);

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
        void *name = D_FE_00114FF8;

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

static __inline__ ApeGeomDef *FindGeomDef(unsigned int hash)
{
    GeomKey key;

    key.hash = hash;
    return FindGeomDefByKey(&key.hash);
}

static __inline__ const char *GeomDefName(ApeGeomDef *def)
{
    return def->vtbl->getName((char *)def + def->vtbl->nameDelta);
}

ApeGeomDef *HEROSKIN_GetSinglePlayerSkinMesh__Fv(void)
{
    const char *name = D_FE_000F4D58[D_FE_000F4D4C];
    ApeGeomDef *def = FindGeomDef(GenerateHash32__7ApeHashPCc(name));

    if (def != 0) {
        Printf__6ApeLogPCce(D_FE_00115130, GeomDefName(def));
    } else {
        Warn__6ApeLogPCce(D_FE_00115198, name);
    }
    return def;
}
