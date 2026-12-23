/* DestroyCB__14AglMaterialMgrP10ApeBaseObj -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a material whose last reference is gone and gives its memory back
 * to the free list of the materials.
 */

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int field_24;                           /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

/* The manager of all materials: a free list that is created on first use. */
typedef struct DeferredMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    unsigned int count;                     /* 0x04 */
} DeferredMgr;

typedef struct DeferredMgrRef {
    DeferredMgr *instance;
} DeferredMgrRef;

typedef struct AglMaterial {
    char pad_00[0xC];
    const VMethod *vtbl;                    /* 0x0C */
    char pad_10[0x90];
} AglMaterial;

extern DeferredMgrRef _t15AglTDeferredMgr1Z11AglMaterial$s_pInst;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z11AglMaterial[];
extern const char D_FE_00128C00[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize,
                                                      unsigned int count, void *allocator, int clear);
extern AglMaterial *ApeBaseObjCast__H1Z11AglMaterial_Pv15ApeEBaseObjType_PX01(void *object, int type);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, unsigned int count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z11AglMaterial;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglMaterial), count, 0, 0);
}

/* The free list of the materials, created on first use. */
static __inline__ ApeFreeList *GetAllocator(DeferredMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00128C00);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

void DestroyCB__14AglMaterialMgrP10ApeBaseObj(void *object)
{
    AglMaterial *material = ApeBaseObjCast__H1Z11AglMaterial_Pv15ApeEBaseObjType_PX01(object, 4);
    ApeFreeList *list;

    material->vtbl[1].func((char *)material + material->vtbl[1].delta, 2);
    list = GetAllocator(_t15AglTDeferredMgr1Z11AglMaterial$s_pInst.instance);
    list->vtbl[4].func((char *)list + list->vtbl[4].delta, material);
}
