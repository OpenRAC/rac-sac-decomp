/* ContainerIFFCB__16ApeEmitterDefMgrRQ23IFF7CReaderPv -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the container chunk of an emitter definition: creates the object,
 * announces it to the registry before and after its sub-chunks are read, and
 * has the particle properties loaded meanwhile reported to it. The result of
 * reading the sub-chunks is not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PointContainerIFFCB__19ApePointInstanceMgrRQ23IFF7CReaderPv.c.
 */

typedef unsigned int u32;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList ApeFreeList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int f24;                                /* 0x24 */
    int f28, f2C, f30;
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
};

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
    void (*notify)();                       /* 0x08 */
    void *notifyArg;                        /* 0x0C */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern const VMethod _vt$11ApeFreeList[];

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->f24 = 0;
}

typedef struct CReader CReader;
extern WorldMgrRef _t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z13ApeEmitterDef[];
extern const char D_FE_00134140[];

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z13ApeEmitterDef;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x80, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00134140);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

struct ApeEmitterDef;
struct AglEmitProperties;

/* The registry of the particle properties. */
typedef struct EmitPropertiesMgr {
    char pad_00[0x8];
    void (*onLoad)(struct AglEmitProperties *properties, void *arg, int type); /* 0x08 */
    void *onLoadArg;                        /* 0x0C */
} EmitPropertiesMgr;

typedef struct EmitPropertiesMgrRef {
    EmitPropertiesMgr *instance;
} EmitPropertiesMgrRef;

extern EmitPropertiesMgrRef _t15AglTResourceMgr1Z17AglEmitProperties$s_pInst;
extern void LoadPropsCB__16ApeEmitterDefMgrP17AglEmitPropertiesPv15AglEOnLoadTypes(struct AglEmitProperties *properties, void *arg, int type);
extern struct ApeEmitterDef *__13ApeEmitterDef(struct ApeEmitterDef *self);
extern int Process__Q23IFF7CReaderPv(CReader *reader, void *object);

/* Allocates an object of the class from its free list. */
static __inline__ struct ApeEmitterDef *NewApeEmitterDef(void)
{
    ApeFreeList *list = GetAllocator(_t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst.instance);
    struct ApeEmitterDef *self = ((struct ApeEmitterDef *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) self = __13ApeEmitterDef(self);
    return self;
}

static __inline__ void Announce(WorldMgr *mgr, void *object, int loaded)
{
    if (mgr->notify != 0) mgr->notify(object, mgr->notifyArg, loaded);
}

static __inline__ void SetOnLoad(void (*onLoad)(struct AglEmitProperties *, void *, int), void *arg)
{
    _t15AglTResourceMgr1Z17AglEmitProperties$s_pInst.instance->onLoad = onLoad;
    _t15AglTResourceMgr1Z17AglEmitProperties$s_pInst.instance->onLoadArg = arg;
}

int ContainerIFFCB__16ApeEmitterDefMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    struct ApeEmitterDef *self = NewApeEmitterDef();

    Announce(_t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst.instance, self, 0);
    SetOnLoad(LoadPropsCB__16ApeEmitterDefMgrP17AglEmitPropertiesPv15AglEOnLoadTypes, self);
    Process__Q23IFF7CReaderPv(reader, self);
    SetOnLoad(0, 0);
    Announce(_t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst.instance, self, 1);
    return 1;
}
