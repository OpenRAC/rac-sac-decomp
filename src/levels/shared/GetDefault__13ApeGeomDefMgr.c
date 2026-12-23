/* GetDefault__13ApeGeomDefMgr -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the stand-in geometry definition; the first call creates it with the
 * default topology as its only level of detail.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ContainerIFFCB__15ApeCameraDefMgrRQ23IFF7CReaderPv.c.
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

typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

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
} ApeIDefBase;

/* One level of detail: the mesh and the distance at which it takes over. */
typedef struct ApeGeomLOD {
    struct AglTopology *topology;           /* 0x00 */
    float switchDist;                       /* 0x04 */
} ApeGeomLOD;

typedef struct ApeGeomDef {
    ApeIDefBase def;                        /* 0x00 */
    unsigned char numLOD;                   /* 0x70 */
    unsigned char shadowMode;               /* 0x71 */
    unsigned char shadowLength;             /* 0x72 */
    char pad_73;
    float field_74;                         /* 0x74 */
    u32 field_78;                           /* 0x78 */
    ApeGeomLOD lods[4];                     /* 0x7C */
    struct ApeSkeletonDef *skeleton;        /* 0x9C */
} ApeGeomDef;

extern WorldMgrRef _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern const char D_FE_00134048[];

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z10ApeGeomDef;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(ApeGeomDef), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00134048);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    u32 uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$11ApeIDefBase[];
extern const VMethod _vt$10ApeGeomDef[];
extern AVec3 _10AVec3Const$ZERO;
extern float _10AVec4Const$ZERO[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void Reset__8ApeAABoxRC5AVec3(AVec3 *box, const AVec3 *point);
extern struct ApeSkeletonDef **__t10ApeTRefPtr1Z14ApeSkeletonDef(struct ApeSkeletonDef **self);
extern struct ApeSkeletonDef **__as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(struct ApeSkeletonDef **self, struct ApeSkeletonDef *skeleton);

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

static __inline__ void ResetDefBase(ApeIDefBase *self)
{
    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    CopyVec4(self->sphere, _10AVec4Const$ZERO);
    self->w60 = 0;
    self->w64 = 0;
    self->b40 = 0;
    self->w68 = 0;
    self->w6C = 0;
}

static __inline__ void ConstructDefBase(ApeIDefBase *self, int type)
{
    ConstructBaseObj(&self->base, type);
    self->base.vtbl = _vt$11ApeIDefBase;
    CopyVec3(&self->bounds[0], &_10AVec3Const$ZERO);
    CopyVec3(&self->bounds[1], &_10AVec3Const$ZERO);
    ResetDefBase(self);
}

static __inline__ void ConstructLODs(ApeGeomLOD *lods)
{
    int i;

    for (i = 3; i != -1; i--) {
        lods->topology = 0;
        lods->switchDist = 0;
        lods++;
    }
}

static __inline__ void ResetGeomDef(ApeGeomDef *self)
{
    ResetDefBase(&self->def);
    self->numLOD = 0;
    self->field_78 = 0;
    self->field_74 = 0.00001f;
    __as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(&self->skeleton, 0);
}

static __inline__ ApeGeomDef *ConstructApeGeomDef(ApeGeomDef *self)
{
    ConstructDefBase(&self->def, 0x11);
    self->def.base.vtbl = _vt$10ApeGeomDef;
    ConstructLODs(self->lods);
    __t10ApeTRefPtr1Z14ApeSkeletonDef(&self->skeleton);
    ResetGeomDef(self);
    return self;
}

/* Memory for one object, from the free list of the class. */
static __inline__ void *AllocApeGeomDef(void)
{
    ApeFreeList *list = GetAllocator(_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst.instance);

    return ((void *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);
}

static __inline__ ApeGeomDef *NewApeGeomDef(void)
{
    void *memory = AllocApeGeomDef();
    ApeGeomDef *self = memory;

    if (memory != 0) self = ConstructApeGeomDef(self);
    return self;
}

/* The stand-in definition, once created. */
extern ApeGeomDef *D_FE_0010A68C;

extern struct AglTopology *GetDefault__14AglTopologyMgr(void);

static __inline__ void SetLOD(ApeGeomLOD *lod, struct AglTopology *topology, float switchDist)
{
    lod->topology = topology;
    lod->switchDist = switchDist;
}

/* Appends one level of detail. */
static __inline__ void AddLOD(ApeGeomDef *self, struct AglTopology *topology, float switchDist)
{
    u32 count = self->numLOD;
    u32 i = count++;

    self->numLOD = count;
    SetLOD(&self->lods[i], topology, switchDist);
}

ApeGeomDef *GetDefault__13ApeGeomDefMgr(void)
{
    if (D_FE_0010A68C == 0) {
        D_FE_0010A68C = NewApeGeomDef();
        AddLOD(D_FE_0010A68C, GetDefault__14AglTopologyMgr(), 50.0f);
    }
    return D_FE_0010A68C;
}
