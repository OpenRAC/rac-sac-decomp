/* LoadLODIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one level of detail of a geometry definition: finds the mesh by the
 * hash of its name, or takes the default one, and appends it with its switch
 * distance.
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

typedef struct CReader CReader;

typedef struct AglTopology {
    ApeBaseObj base;                        /* 0x00 */
    char pad_10[0x120];
    u32 hash;                               /* 0x130 */
    char pad_134[0xC];
} AglTopology;

/* One level of detail: the mesh and the distance at which it takes over. */
typedef struct ApeGeomLOD {
    struct AglTopology *topology;           /* 0x00 */
    float switchDist;                       /* 0x04 */
} ApeGeomLOD;

typedef struct ApeGeomDef {
    ApeBaseObj base;                        /* 0x00 */
    char pad_10[0x60];
    unsigned char numLOD;                   /* 0x70 */
    char pad_71[0xB];
    ApeGeomLOD lods[4];                     /* 0x7C */
} ApeGeomDef;

/* A hashed name. The empty text member is inferred from the stack slot of the local only. */
typedef struct ApeHashStr {
    u32 hash;                               /* 0x00 */
    char text[0];                           /* 0x04 */
} ApeHashStr;

/* The chunk as stored in the file. */
typedef struct LODChunk {
    u32 meshHash;                           /* 0x00 */
    float switchDist;                       /* 0x04 */
} LODChunk;

extern WorldMgrRef _t15AglTDeferredMgr1Z11AglTopology$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z11AglTopology[];
extern const char D_FE_00134630[];

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z11AglTopology;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglTopology), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00134630);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

extern const char D_FE_001344D8[];
extern const char D_FE_001344E8[];

extern void *memset(void *dst, int value, u32 size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern ApeGeomDef *ApeBaseObjCast__H1Z10ApeGeomDef_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern AglTopology *GetFirstObject__t12ApeTFreeList1Z11AglTopology(ApeFreeList *self);
extern AglTopology *GetNextObject__t12ApeTFreeList1Z11AglTopologyP11AglTopology(ApeFreeList *self, AglTopology *object);
extern AglTopology *GetDefault__14AglTopologyMgr(void);
extern void SetName__11AglTopologyPCc(AglTopology *self, const char *name);

/* Zeroes an object. */
static __inline__ void Clear(void *object, u32 size)
{
    memset(object, 0, size);
}

static __inline__ AglTopology *FindObject(WorldMgr *mgr, const ApeHashStr *name)
{
    AglTopology *object;

    for (object = GetFirstObject__t12ApeTFreeList1Z11AglTopology(GetAllocator(mgr)); object != 0;
         object = GetNextObject__t12ApeTFreeList1Z11AglTopologyP11AglTopology(mgr->allocator, object)) {
        if (object->hash == name->hash) return object;
    }
    return 0;
}

/* The live topology of that name; one waiting for destruction does not count. */
static __inline__ AglTopology *FindTopology(const ApeHashStr *name)
{
    AglTopology *object;

    if (name->hash == 0) return 0;
    object = FindObject(_t15AglTDeferredMgr1Z11AglTopology$s_pInst.instance, name);
    if (object != 0) object = object->base.refCount > 0 ? object : 0;
    return object;
}

static __inline__ const char *GetName(ApeGeomDef *self)
{
    const VMethod *vtbl = self->base.vtbl;

    return ((const char *(*)(void *))vtbl[3].func)((char *)self + vtbl[3].delta);
}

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

int LoadLODIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    LODChunk chunk;
    unsigned char version;
    ApeGeomDef *self;
    AglTopology *topology;

    Clear(&chunk, sizeof(chunk));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRUiPCc(reader, &chunk.meshHash, D_FE_001344D8);
    Read__Q23IFF7CReaderRfPCc(reader, &chunk.switchDist, D_FE_001344E8);
    self = ApeBaseObjCast__H1Z10ApeGeomDef_Pv15ApeEBaseObjType_PX01(parent, 0x11);
    {
        ApeHashStr name;

        name.hash = chunk.meshHash;
        topology = FindTopology(&name);
    }
    if (topology == 0) {
        topology = GetDefault__14AglTopologyMgr();
    } else {
        SetName__11AglTopologyPCc(topology, GetName(self));
    }
    AddLOD(self, topology, chunk.switchDist);
    return 1;
}
