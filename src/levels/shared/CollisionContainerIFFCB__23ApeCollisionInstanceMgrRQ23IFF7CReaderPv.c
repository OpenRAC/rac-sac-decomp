/* CollisionContainerIFFCB__23ApeCollisionInstanceMgrRQ23IFF7CReaderPv -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the container chunk of a collision instance: creates the object, announces
 * it to the registry, reads its sub-chunks and announces it again as loaded.
 * Adapted from rac-sac-decomp src/levels/shared/ContainerIFFCB__18ApeCollisionDefMgrRQ23IFF7CReaderPv.c.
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

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    u32 type : 6;                           /* 0x02 */
    u32 id : 22;                            /* 0x04 */
    u32 flags : 4;
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
} ApeBaseObj;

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

extern WorldMgrRef _t12ApeTWorldMgr1Z20ApeCollisionInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z20ApeCollisionInstance[];
extern const char D_FE_00134F78[];

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z20ApeCollisionInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00134F78);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

/* An instance placed in the world: its transform and collision data. */
typedef struct ApeCollisionInstance {
    ApeBaseObj base;                        /* 0x00 */
    char pad_10[0x10];
    u128 transform[4];                      /* 0x20 */
    u32 unk_60;                             /* 0x60 */
    u32 unk_64;                             /* 0x64 */
    unsigned char unk_68;                   /* 0x68 */
} ApeCollisionInstance;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$20ApeCollisionInstance[];
extern const u128 _9AMtxConst$IDENTITY[4];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);

static __inline__ void CopyMtx(u128 *dst, const u128 *src)
{
    u128 x = src[0];
    u128 y = src[1];
    u128 z = src[2];
    u128 w = src[3];

    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
}

static __inline__ void ConstructBaseObj(ApeBaseObj *self, int type)
{
    self->refCount = 1;
    self->type = type;
    self->vtbl = _vt$10ApeBaseObj;
    self->id = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->flags = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

static __inline__ void ConstructInstance(ApeCollisionInstance *self)
{
    ConstructBaseObj(&self->base, 0xB);
    self->base.vtbl = _vt$20ApeCollisionInstance;
    CopyMtx(self->transform, _9AMtxConst$IDENTITY);
    self->unk_60 = 0;
    self->unk_64 = 0;
    self->unk_68 = 0;
}

/* Allocates an instance from the free list of the class. */
static __inline__ ApeCollisionInstance *NewInstance(void)
{
    ApeFreeList *list = GetAllocator(_t12ApeTWorldMgr1Z20ApeCollisionInstance$s_pInst.instance);
    ApeCollisionInstance *self = ((ApeCollisionInstance *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) ConstructInstance(self);
    return self;
}

typedef struct CReader CReader;
extern void Process__Q23IFF7CReaderPv(CReader *reader, void *object);

static __inline__ void Announce(WorldMgr *mgr, void *object, int loaded)
{
    if (mgr->notify != 0) mgr->notify(object, mgr->notifyArg, loaded);
}

int CollisionContainerIFFCB__23ApeCollisionInstanceMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    ApeCollisionInstance *self = NewInstance();

    Announce(_t12ApeTWorldMgr1Z20ApeCollisionInstance$s_pInst.instance, self, 0);
    Process__Q23IFF7CReaderPv(reader, self);
    Announce(_t12ApeTWorldMgr1Z20ApeCollisionInstance$s_pInst.instance, self, 1);
    return 1;
}
