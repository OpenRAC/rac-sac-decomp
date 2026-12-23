/* HEROSKIN_GetPlayerSkinInstance__F12SPHeroSkinId -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the geometry instance whose name hash is that of the given player
 * skin, or null when it is not loaded.
 *
 * Adapted from rac-sac-decomp src/levels/30_boss/GetTextureIDUseTxtName__14DrawObjManagerUi_L30.c.
 */

struct ApeAllocator;

typedef struct ApeLList {
    void *head;                 /* 0x00 */
    void *tail;                 /* 0x04 */
    int count;                  /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];          /* 0x00 */
    void *field_24;             /* 0x24 */
    char pad_28[0xC];
    const char *name;           /* 0x34 */
    const void *vtable;         /* 0x38 */
} ApeFreeList;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;          /* 0x00 */
    unsigned int count;         /* 0x04 */
} ApeTWorldMgr;

typedef struct ApeHash {
    unsigned int value;         /* 0x00 */
} ApeHash;

typedef struct ApeGeomInstance {
    char pad_00[0xC8];
    ApeHash hash;               /* 0xC8 */
    char pad_CC[0x84];
} ApeGeomInstance;

extern const char *D_FE_000F4D58[];
extern const char D_FE_001150D0[];
extern ApeTWorldMgr *_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern const unsigned char _vt$11ApeFreeList[];
extern const unsigned char _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern ApeGeomInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern ApeGeomInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(ApeFreeList *self, ApeGeomInstance *object);

static __inline__ void CreateList(ApeTWorldMgr *mgr)
{
    ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_FE_001150D0;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->name = name;
    list->field_24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z15ApeGeomInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(ApeGeomInstance), count, 0, 0);
    mgr->list = list;
}

static __inline__ ApeGeomInstance *FindByHash(ApeTWorldMgr *mgr, const ApeHash *hash)
{
    ApeGeomInstance *object;

    if (mgr->list == 0) {
        CreateList(mgr);
    }
    for (object = GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(mgr->list); object != 0;
         object = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, object)) {
        if (object->hash.value == hash->value) {
            return object;
        }
    }
    return 0;
}

ApeGeomInstance *HEROSKIN_GetPlayerSkinInstance__F12SPHeroSkinId(int skin)
{
    ApeHash hash;

    hash.value = GenerateHash32__7ApeHashPCc(D_FE_000F4D58[skin]);
    return FindByHash(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst, &hash);
}
