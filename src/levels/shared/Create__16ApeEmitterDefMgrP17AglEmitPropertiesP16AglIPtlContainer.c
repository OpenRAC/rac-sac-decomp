/* Create__16ApeEmitterDefMgrP17AglEmitPropertiesP16AglIPtlContainer -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an emitter definition from the free list of its class and attaches the
 * given emit properties and particle container.
 * The pointers that the two assignments return are not used.
 * Adapted from rac-sac-decomp src/levels/shared/EmitterContainerIFFCB__21ApeEmitterInstanceMgrRQ23IFF7CReaderPv.c.
 */

typedef unsigned int u32;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    void *allocator;                        /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    u32 count;                              /* 0x04 */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z13ApeEmitterDef[];
extern WorldMgrRef _t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst;
extern const char D_FE_00134140[];

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->allocator = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z13ApeEmitterDef;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x80, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetFreeList(WorldMgr *mgr)
{
    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00134140);
        mgr->list = list;
    }
    return mgr->list;
}

typedef struct ApeEmitterDef {
    char pad_00[0x70];
    void *props;                            /* 0x70 */
    void *container;                        /* 0x74 */
} ApeEmitterDef;

extern ApeEmitterDef *__13ApeEmitterDef(ApeEmitterDef *self);
extern void *__as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(void *self, void *props);
extern void *__as__t10ApeTRefPtr1Z16AglIPtlContainerP16AglIPtlContainer(void *self, void *container);

/* Allocates a definition from the free list of the class. */
static __inline__ ApeEmitterDef *NewApeEmitterDef(void)
{
    ApeFreeList *list = GetFreeList(_t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst.instance);
    ApeEmitterDef *self = ((ApeEmitterDef *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) {
        self = __13ApeEmitterDef(self);
    }
    return self;
}

ApeEmitterDef *Create__16ApeEmitterDefMgrP17AglEmitPropertiesP16AglIPtlContainer(void *props, void *container)
{
    ApeEmitterDef *def = NewApeEmitterDef();

    __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(&def->props, props);
    __as__t10ApeTRefPtr1Z16AglIPtlContainerP16AglIPtlContainer(&def->container, container);
    return def;
}
