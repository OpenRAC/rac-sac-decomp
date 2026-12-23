/* Flush__25AglDeferredDestructionMgr -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every queued object whose tick has passed, advances the ticker and
 * tells whether the queue is empty.
 */

typedef unsigned int u32;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                  /* 0x00 */
    ApeLList free;                  /* 0x0C */
    ApeLList blocks;                /* 0x18 */
    int field_24;                   /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const VMethod *vtbl;            /* 0x38 */
} ApeFreeList;

/* The live objects of one class: a free list created on first use. */
typedef struct ObjAllocator {
    ApeFreeList *list;              /* 0x00 */
    u32 count;                      /* 0x04 */
} ObjAllocator;

extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z25AglDeferredDestructionObj[];
extern const char D_FE_00129970[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);

/* An object waiting to be destroyed. */
typedef struct AglDeferredDestructionObj {
    void *object;                   /* 0x00 */
    u32 ticker;                     /* 0x04 */
    void (*destroy)(void *object);  /* 0x08 */
} AglDeferredDestructionObj;

extern ObjAllocator _25AglDeferredDestructionMgr$s_Allocator;
extern u32 _25AglDeferredDestructionMgr$s_destroyTicker;

extern AglDeferredDestructionObj *GetFirstObject__t12ApeTFreeList1Z25AglDeferredDestructionObj(ApeFreeList *list);
extern AglDeferredDestructionObj *GetNextObject__t12ApeTFreeList1Z25AglDeferredDestructionObjP25AglDeferredDestructionObj(ApeFreeList *list, AglDeferredDestructionObj *obj);
extern void UpdateTicker__25AglDeferredDestructionMgr(void);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z25AglDeferredDestructionObj;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglDeferredDestructionObj), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetList(ObjAllocator *allocator)
{
    if (allocator->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, allocator->count, D_FE_00129970);
        allocator->list = list;
    }
    return allocator->list;
}

static __inline__ AglDeferredDestructionObj *GetFirst(ObjAllocator *allocator)
{
    return GetFirstObject__t12ApeTFreeList1Z25AglDeferredDestructionObj(GetList(allocator));
}

static __inline__ AglDeferredDestructionObj *GetNext(ObjAllocator *allocator, AglDeferredDestructionObj *obj)
{
    return GetNextObject__t12ApeTFreeList1Z25AglDeferredDestructionObjP25AglDeferredDestructionObj(allocator->list, obj);
}

static __inline__ void FreeObj(ObjAllocator *allocator, AglDeferredDestructionObj *obj)
{
    ApeFreeList *list = GetList(allocator);

    list->vtbl[4].func((char *)list + list->vtbl[4].delta, obj);
}

int Flush__25AglDeferredDestructionMgr(void)
{
    AglDeferredDestructionObj *obj;
    AglDeferredDestructionObj *next;

    next = GetFirst(&_25AglDeferredDestructionMgr$s_Allocator);
    while ((obj = next) != 0) {
        next = GetNext(&_25AglDeferredDestructionMgr$s_Allocator, obj);
        if (_25AglDeferredDestructionMgr$s_destroyTicker >= obj->ticker) {
            obj->destroy(obj->object);
            FreeObj(&_25AglDeferredDestructionMgr$s_Allocator, obj);
        }
    }
    UpdateTicker__25AglDeferredDestructionMgr();
    return GetFirst(&_25AglDeferredDestructionMgr$s_Allocator) == 0;
}
