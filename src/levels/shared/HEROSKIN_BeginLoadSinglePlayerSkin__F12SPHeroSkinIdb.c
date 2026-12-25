/* HEROSKIN_BeginLoadSinglePlayerSkin__F12SPHeroSkinIdb -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects a single player skin, looks up its geometry definition by name and
 * hides the geometry instance found under the same name. Returns whether the
 * definition was found. The second parameter is not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HEROSKIN_SwapGeomDef__Fv_L01.c.
 */

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                      /* 0x60 */
} ApeGeomDef;

typedef struct ApeGeomInstance {
    char pad_00[0xC8];
    unsigned int hash;                      /* 0xC8 */
} ApeGeomInstance;

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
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

extern ApeTWorldMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(ApeFreeList *self, ApeGeomDef *obj);
extern ApeTWorldMgr *_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern unsigned char _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern ApeGeomInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern ApeGeomInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(ApeFreeList *self, ApeGeomInstance *obj);
extern unsigned char _vt$11ApeFreeList[];
extern const char D_FE_00114FF8[];
extern const char D_FE_001150D0[];
extern const char D_FE_001150B0[];
extern const char *D_FE_000F4D58[];
extern int D_FE_000F4D4C;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

/* Finds the loaded geometry definition whose name has the given hash. */
static __inline__ ApeGeomDef *SearchApeGeomDef(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomDef *obj;

    for (obj = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); obj != 0;
         obj = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, obj)) {
        unsigned int hash = *key;

        if (obj->hash == hash) {
            return obj;
        }
    }
    return 0;
}

/* The same search in the global manager, whose list is made on first use. */
static __inline__ ApeGeomDef *FindApeGeomDefByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        const char *name = D_FE_00114FF8;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->name = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z10ApeGeomDef;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
        mgr->list = list;
    }
    return SearchApeGeomDef(mgr, key);
}

static __inline__ ApeGeomDef *FindApeGeomDef(const char *name)
{
    GeomKey key;

    key.hash = GenerateHash32__7ApeHashPCc(name);
    return FindApeGeomDefByKey(&key.hash);
}

/* Finds the loaded geometry instance whose name has the given hash. */
static __inline__ ApeGeomInstance *SearchApeGeomInstance(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomInstance *obj;

    for (obj = GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(mgr->list); obj != 0;
         obj = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, obj)) {
        unsigned int hash = obj->hash;

        if (hash == *key) {
            return obj;
        }
    }
    return 0;
}

/* The same search in the global manager, whose list is made on first use. */
static __inline__ ApeGeomInstance *FindApeGeomInstanceByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        const char *name = D_FE_001150D0;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->name = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z15ApeGeomInstance;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x150, count, 0, 0);
        mgr->list = list;
    }
    return SearchApeGeomInstance(mgr, key);
}

static __inline__ ApeGeomInstance *FindApeGeomInstance(const char *name)
{
    GeomKey key;

    key.hash = GenerateHash32__7ApeHashPCc(name);
    return FindApeGeomInstanceByKey(&key.hash);
}

int HEROSKIN_BeginLoadSinglePlayerSkin__F12SPHeroSkinIdb(int skin, int async)
{
    const char *name = D_FE_000F4D58[skin];
    int found = 0;

    D_FE_000F4D4C = skin;
    if (name != 0 && name[0] != 0) {
        if (FindApeGeomDef(name) == 0) {
            Warn__6ApeLogPCce(D_FE_001150B0, name);
        } else {
            found = 1;
        }
    }
    if (found == 1) {
        ApeGeomInstance *instance = FindApeGeomInstance(name);

        if (instance != 0) {
            SetVisible__6ApeObjbT1(instance, 0, 0);
        }
    }
    return found;
}
