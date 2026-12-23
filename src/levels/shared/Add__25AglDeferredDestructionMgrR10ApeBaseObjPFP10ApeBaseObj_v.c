/* Add__25AglDeferredDestructionMgrR10ApeBaseObjPFP10ApeBaseObj_v -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues an object for destruction two ticks from now, when the hardware has
 * finished with it; the list of requests is created on first use.
 */

typedef struct ApeBaseObj ApeBaseObj;
typedef void (*DestroyFn)(ApeBaseObj *obj);
typedef struct ApeAllocator ApeAllocator;

typedef struct AglDeferredDestructionObj {
    ApeBaseObj *obj;                        /* 0x00 */
    unsigned int tick;                      /* 0x04 */
    DestroyFn destroy;                      /* 0x08 */
} AglDeferredDestructionObj;

typedef struct VMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void *(*fn)(void *self);                /* 0x04 */
} VMethod;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const VMethod *vtable;                  /* 0x38 */
} ApeFreeList;

typedef struct DestructionAllocator {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} DestructionAllocator;

extern unsigned int _25AglDeferredDestructionMgr$s_destroyTicker;
extern DestructionAllocator _25AglDeferredDestructionMgr$s_Allocator;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z25AglDeferredDestructionObj[];
extern const char D_FE_00129970[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(
    ApeFreeList *self, unsigned int elementSize, unsigned int count, ApeAllocator *allocator, int clear);

static __inline__ AglDeferredDestructionObj *NewRequest(DestructionAllocator *self)
{
    if (self->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = self->count;
        const char *name = D_FE_00129970;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->name = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z25AglDeferredDestructionObj;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglDeferredDestructionObj), count, 0, 0);
        self->list = list;
    }
    return self->list->vtable[3].fn((char *)self->list + self->list->vtable[3].delta);
}

void Add__25AglDeferredDestructionMgrR10ApeBaseObjPFP10ApeBaseObj_v(ApeBaseObj *obj, DestroyFn destroy)
{
    unsigned int tick = _25AglDeferredDestructionMgr$s_destroyTicker + 2;
    AglDeferredDestructionObj *request = NewRequest(&_25AglDeferredDestructionMgr$s_Allocator);

    if (request != 0) {
        request->obj = obj;
        request->tick = tick;
        request->destroy = destroy;
    }
}
