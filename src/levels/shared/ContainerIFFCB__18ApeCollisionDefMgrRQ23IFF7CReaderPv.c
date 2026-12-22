/* ContainerIFFCB__18ApeCollisionDefMgrRQ23IFF7CReaderPv -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the container chunk of a definition: creates the object, announces it
 * to the registry, reads its sub-chunks and announces it again as loaded.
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

typedef struct CReader CReader;
typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));
extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeCollisionDef$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z15ApeCollisionDef[];
extern const char D_FE_00134200[];

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z15ApeCollisionDef;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC0, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00134200);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

/* The common part of all definitions. */
typedef struct ApeIDefBase {
    ApeBaseObj base;                        /* 0x00 */
    AVec3 bounds[2];                        /* 0x10 */
    float sphere[4];                        /* 0x30 */
    unsigned char b40;                      /* 0x40 */
    char pad_41[0x1F];
    u32 w60;                                /* 0x60 */
    u32 w64;                                /* 0x64 */
    u32 w68;                                /* 0x68 */
    u32 w6C;                                /* 0x6C */
    AVec3 transform[4];                     /* 0x70 */
    u32 wB0;                                /* 0xB0 */
    char pad_B4[0xA];
    unsigned char bBE;                      /* 0xBE */
} ApeCollisionDef;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$11ApeIDefBase[];
extern const VMethod _vt$15ApeCollisionDef[];
extern AVec3 _10AVec3Const$ZERO;
extern float _10AVec4Const$ZERO[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void Reset__8ApeAABoxRC5AVec3(AVec3 *box, const AVec3 *point);
extern void Reset__15ApeCollisionDef(ApeCollisionDef *self);
extern void Process__Q23IFF7CReaderPv(CReader *reader, void *object);
extern AVec3 _9AMtxConst$IDENTITY[4];

static __inline__ void CopyMtx(AVec3 *dst, const AVec3 *src)
{
    AVec3 x = src[0];
    AVec3 y = src[1];
    AVec3 z = src[2];
    AVec3 w = src[3];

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

static __inline__ void CopyVec3(AVec3 *dst, const AVec3 *src)
{
    *dst = *src;
}

static __inline__ void CopyVec4(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static __inline__ void ConstructDefBase(ApeCollisionDef *self, int type)
{
    ConstructBaseObj(&self->base, type);
    self->base.vtbl = _vt$11ApeIDefBase;
    CopyVec3(&self->bounds[0], &_10AVec3Const$ZERO);
    CopyVec3(&self->bounds[1], &_10AVec3Const$ZERO);
    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    CopyVec4(self->sphere, _10AVec4Const$ZERO);
    self->w60 = 0;
    self->w64 = 0;
    self->b40 = 0;
    self->w68 = 0;
    self->w6C = 0;
}

static __inline__ void ConstructApeCollisionDef(ApeCollisionDef *self)
{
    ConstructDefBase(self, 0x16);
    self->base.vtbl = _vt$15ApeCollisionDef;
    self->bBE = 0;
    CopyMtx(self->transform, _9AMtxConst$IDENTITY);
    self->wB0 = 0;
    Reset__15ApeCollisionDef(self);
}

/* Allocates an object of the class from its free list. */
static __inline__ ApeCollisionDef *NewApeCollisionDef(void)
{
    ApeFreeList *list = GetAllocator(_t12ApeTWorldMgr1Z15ApeCollisionDef$s_pInst.instance);
    ApeCollisionDef *self = ((ApeCollisionDef *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) ConstructApeCollisionDef(self);
    return self;
}

static __inline__ void Announce(WorldMgr *mgr, void *object, int loaded)
{
    if (mgr->notify != 0) mgr->notify(object, mgr->notifyArg, loaded);
}

int ContainerIFFCB__18ApeCollisionDefMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    ApeCollisionDef *self = NewApeCollisionDef();

    Announce(_t12ApeTWorldMgr1Z15ApeCollisionDef$s_pInst.instance, self, 0);
    Process__Q23IFF7CReaderPv(reader, self);
    Announce(_t12ApeTWorldMgr1Z15ApeCollisionDef$s_pInst.instance, self, 1);
    return 1;
}
