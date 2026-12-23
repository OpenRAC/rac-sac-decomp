/* Clone__11AglTopology -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a topology that shares this one's sub-meshes, gives it a cloned
 * material for each of them, and copies the shadow settings, the bounding
 * sphere and the hashes.
 */

typedef unsigned int u32;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                 /* 0x00 */
    u32 type : 6;                   /* 0x02 */
    u32 id : 22;                    /* 0x04 */
    u32 flags : 4;
    void *tag;                      /* 0x08 */
    const VMethod *vtbl;            /* 0x0C */
} ApeBaseObj;

typedef struct AglMaterial {
    ApeBaseObj base;                /* 0x00 */
} AglMaterial;

typedef struct AglSubMesh {
    ApeBaseObj base;                /* 0x00 */
    AglMaterial *material;          /* 0x10 */
} AglSubMesh;

typedef struct AglTopologySlot {
    AglSubMesh *mesh;               /* 0x00 */
    AglMaterial *material;          /* 0x04 */
} AglTopologySlot;

typedef struct Sphere {
    float x, y, z;                  /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct AglTopology {
    ApeBaseObj base;                /* 0x000 */
    AglTopologySlot slots[32];      /* 0x010 */
    unsigned short slotCount;       /* 0x110 */
    unsigned char castsShadow : 1;  /* 0x112 */
    unsigned char discShadow : 1;
    unsigned char drawWithShadow : 1;
    unsigned char flag3 : 1;
    char pad_113[0xD];
    Sphere sphere;                  /* 0x120 */
    u32 nameHash;                   /* 0x130 */
    u32 shadowLength;               /* 0x134 */
    void *shadowCaster;             /* 0x138 */
    u32 field13C;                   /* 0x13C */
} __attribute__((aligned(16))) AglTopology;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                  /* 0x00 */
    ApeLList free;                  /* 0x0C */
    ApeLList blocks;                /* 0x18 */
    int f24;                        /* 0x24 */
    int f28, f2C, f30;
    const char *name;               /* 0x34 */
    const VMethod *vtbl;            /* 0x38 */
} ApeFreeList;

/* The registry of every live object of one class. */
typedef struct DeferredMgr {
    ApeFreeList *allocator;         /* 0x00 */
    int count;                      /* 0x04 */
} DeferredMgr;

typedef struct DeferredMgrRef {
    DeferredMgr *instance;
} DeferredMgrRef;

extern DeferredMgrRef _t15AglTDeferredMgr1Z11AglTopology$s_pInst;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z11AglTopology[];
extern const char D_FE_00129180[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern AglTopology *__11AglTopology(AglTopology *self);
extern AglMaterial *Clone__15AglMaterialBase(AglMaterial *self);
extern void AddMesh__11AglTopologyR10AglSubMeshP11AglMaterial(AglTopology *self, AglSubMesh *mesh, AglMaterial *material);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->f24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z11AglTopology;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglTopology), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(DeferredMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00129180);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

/* Allocates a topology from its free list. */
static __inline__ AglTopology *NewTopology(void)
{
    ApeFreeList *list = GetAllocator(_t15AglTDeferredMgr1Z11AglTopology$s_pInst.instance);
    AglTopology *self = ((AglTopology *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) self = __11AglTopology(self);
    return self;
}

/* Reads a reference to a material; the C form of a smart pointer's accessor. */
static __inline__ AglMaterial *GetMaterialRef(AglMaterial *const *ref)
{
    return *ref;
}

/* The material override of a slot, or the sub-mesh's own material. */
static __inline__ AglMaterial *GetMaterial(const AglTopology *self, int i)
{
    if (GetMaterialRef(&self->slots[i].material) != 0) {
        return GetMaterialRef(&self->slots[i].material);
    }
    return self->slots[i].mesh->material;
}

static __inline__ void ReleaseObj(ApeBaseObj *self)
{
    self->vtbl[2].func((char *)self + self->vtbl[2].delta);
}

static __inline__ void CopySphere(Sphere *dst, const Sphere *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->radius = src->radius;
}

AglTopology *Clone__11AglTopology(AglTopology *self)
{
    AglTopology *copy = NewTopology();
    int i;

    for (i = 0; i < self->slotCount; i++) {
        AglSubMesh *mesh = self->slots[i].mesh;
        AglMaterial *material = GetMaterial(self, i) != 0 ? GetMaterial(self, i) : mesh->material;

        material = Clone__15AglMaterialBase(material);
        AddMesh__11AglTopologyR10AglSubMeshP11AglMaterial(copy, mesh, material);
        ReleaseObj(&material->base);
    }
    copy->castsShadow = self->castsShadow;
    copy->discShadow = self->discShadow;
    copy->drawWithShadow = self->drawWithShadow;
    copy->shadowCaster = self->shadowCaster;
    CopySphere(&copy->sphere, &self->sphere);
    copy->nameHash = self->nameHash;
    copy->field13C = self->field13C;
    copy->shadowLength = self->shadowLength;
    return copy;
}
