/* Create__11AglLightMgr -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a light from the free list of the lights, which is created on first
 * use, and constructs it.
 */

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void *(*func)();                /* 0x04 */
} VMethod;

typedef struct ApeFreeList {
    ApeLList used;                  /* 0x00 */
    ApeLList free;                  /* 0x0C */
    ApeLList blocks;                /* 0x18 */
    int field_24;                   /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const VMethod *vtbl;            /* 0x38 */
} ApeFreeList;

/* The free list all lights come from and how many lights a block holds. */
typedef struct LightAllocator {
    ApeFreeList *list;              /* 0x00 */
    unsigned int count;             /* 0x04 */
} LightAllocator;

typedef struct AglLight AglLight;

extern LightAllocator _11AglLightMgr$s_Allocator;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z8AglLight[];
extern const char D_FE_00129290[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern AglLight *__8AglLight(AglLight *self);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ void ConstructLightList(ApeFreeList *list, unsigned int count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z8AglLight;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x140, count, 0, 0);
}

/* The free list of the lights, created on first use. */
static __inline__ ApeFreeList *GetAllocator(LightAllocator *allocator)
{
    if (allocator->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructLightList(list, allocator->count, D_FE_00129290);
        allocator->list = list;
    }
    return allocator->list;
}

AglLight *Create__11AglLightMgr(void)
{
    ApeFreeList *list = GetAllocator(&_11AglLightMgr$s_Allocator);
    AglLight *light = list->vtbl[3].func((char *)list + list->vtbl[3].delta);

    if (light != 0)
        light = __8AglLight(light);
    return light;
}
