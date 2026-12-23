/* Add__19AglPostProcMaskBaseUi -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a mask that uses the live material with the given name hash, taking a
 * reference on the material and on its textures.
 */

struct ApeAllocator;
struct AglPostProcMaskBase;

typedef struct ApeLList {
    void *head;                 /* 0x00 */
    void *tail;                 /* 0x04 */
    int count;                  /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];          /* 0x00 */
    void *field_24;             /* 0x24 */
    char pad_28[0xC];
    const char *name;           /* 0x34 */
    void *vtable;               /* 0x38 */
} ApeFreeList;

/* The deferred material manager: a free list created on first use. */
typedef struct MaterialMgr {
    ApeFreeList *list;          /* 0x00 */
    unsigned int count;         /* 0x04 */
} MaterialMgr;

typedef struct AglTexture {
    unsigned short refCount;    /* 0x00 */
} AglTexture;

typedef struct AglMaterial {
    short refCount;             /* 0x00 */
    char pad_02[0x12];
    AglTexture *textures[4];    /* 0x14 */
    unsigned int hash;          /* 0x24 */
    unsigned char textureCount; /* 0x28 */
} AglMaterial;

typedef struct AglMaskContainer {
    AglMaterial *material;      /* 0x00 */
} AglMaskContainer;

extern MaterialMgr *_t15AglTDeferredMgr1Z11AglMaterial$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z11AglMaterial[];
extern const char D_FE_00128C00[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern AglMaterial *GetFirstObject__t12ApeTFreeList1Z11AglMaterial(ApeFreeList *self);
extern AglMaterial *GetNextObject__t12ApeTFreeList1Z11AglMaterialP11AglMaterial(ApeFreeList *self, AglMaterial *material);
extern AglMaskContainer *Add__19AglPostProcMaskBase(struct AglPostProcMaskBase *self);

static __inline__ void CreateList(MaterialMgr *mgr)
{
    ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_FE_00128C00;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->name = name;
    list->field_24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z11AglMaterial;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
    mgr->list = list;
}

static __inline__ AglMaterial *FindInMgr(MaterialMgr *mgr, const unsigned int *key)
{
    AglMaterial *material;

    for (material = GetFirstObject__t12ApeTFreeList1Z11AglMaterial(mgr->list); material != 0;
         material = GetNextObject__t12ApeTFreeList1Z11AglMaterialP11AglMaterial(mgr->list, material)) {
        if (material->hash == *key) {
            return material;
        }
    }
    return 0;
}

/* The live material with this hash, or null when it is unknown or unreferenced. */
static __inline__ AglMaterial *FindLiveMaterial(const unsigned int *key)
{
    MaterialMgr *mgr;
    AglMaterial *material;

    if (*key == 0) {
        return 0;
    }
    mgr = _t15AglTDeferredMgr1Z11AglMaterial$s_pInst;
    if (mgr->list == 0) {
        CreateList(mgr);
    }
    material = FindInMgr(mgr, key);
    if (material != 0) {
        material = material->refCount > 0 ? material : 0;
    }
    return material;
}

static __inline__ void AddReference(AglMaterial *material)
{
    unsigned int i;

    material->refCount++;
    for (i = 0; i < material->textureCount; i++)
        material->textures[i]->refCount++;
}

AglMaskContainer *Add__19AglPostProcMaskBaseUi(struct AglPostProcMaskBase *self, unsigned int hash)
{
    AglMaterial *material = FindLiveMaterial(&hash);
    AglMaskContainer *mask;

    AddReference(material);
    mask = Add__19AglPostProcMaskBase(self);
    mask->material = material;
    return mask;
}
