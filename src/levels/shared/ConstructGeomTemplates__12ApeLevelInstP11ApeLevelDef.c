/* ConstructGeomTemplates__12ApeLevelInstP11ApeLevelDef -- 1076 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the geometry templates of a level: each one is a named copy of a
 * loaded geometry in which the textures listed by the template are replaced.
 * Stops at the first template whose source geometry is not loaded.
 */

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0x2E];
    unsigned int hash;                      /* 0x30 */
} AglTexture;

typedef struct AglMaterialBase {
    char pad_00[0x14];
    AglTexture *textures[5];                /* 0x14 */
    unsigned char numTextures;              /* 0x28 */
} AglMaterialBase;

typedef struct AglSubMesh {
    char pad_00[0x10];
    AglMaterialBase *material;              /* 0x10 */
} AglSubMesh;

typedef struct MeshPart {
    AglSubMesh *subMesh;                    /* 0x00 */
    AglMaterialBase *material;              /* 0x04 */
} MeshPart;

typedef struct Mesh {
    char pad_00[0x10];
    MeshPart parts[32];                     /* 0x10 */
    unsigned short numParts;                /* 0x110 */
} Mesh;

typedef struct GeomLod {
    Mesh *mesh;                             /* 0x00 */
    float distance;                         /* 0x04 */
} GeomLod;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                      /* 0x60 */
    char pad_64[0xC];
    unsigned char numLods;                  /* 0x70 */
    char pad_71[0xB];
    GeomLod lods[4];                        /* 0x7C */
} ApeGeomDef;

typedef struct BinMapEntry {
    unsigned int key;                       /* 0x00 */
    unsigned int value;                     /* 0x04 */
} BinMapEntry;

typedef struct ApeTBinMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    char pad_04[0xC];
    BinMapEntry *items;                     /* 0x10 */
    int flags;                              /* 0x14 */
    int field_18;                           /* 0x18 */
    int current;                            /* 0x1C */
} ApeTBinMap;

typedef struct GeomTemplate {
    char name[0x68];                        /* 0x00 */
    unsigned int geomHash;                  /* 0x68 */
    ApeTBinMap textures;                    /* 0x6C */
} GeomTemplate;

typedef struct GeomTemplateArray {
    GeomTemplate **items;                   /* 0x00 */
    unsigned short count;                   /* 0x04 */
} GeomTemplateArray;

typedef struct ApeLevelDef {
    char pad_00[0x260];
    GeomTemplateArray geomTemplates;        /* 0x260 */
} ApeLevelDef;

typedef struct ApeLevelInst ApeLevelInst;
struct ApeAllocator;

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    void *vtable;                           /* 0x38 */
} ApeFreeList;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} ApeTWorldMgr;

typedef struct AglTDeferredMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} AglTDeferredMgr;

/* A search key kept on the stack. */
typedef struct HashKey {
    unsigned int hash;                      /* 0x00 */
    char pad_04[4];
} HashKey;

extern ApeTWorldMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern AglTDeferredMgr *_t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern unsigned char _vt$t12ApeTFreeList1Z10AglTexture[];
extern const char D_FE_001122D8[];
extern const char D_FE_00112328[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(ApeFreeList *self, ApeGeomDef *def);
extern AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(ApeFreeList *self);
extern AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(ApeFreeList *self, AglTexture *texture);
extern ApeGeomDef *Clone__10ApeGeomDef(ApeGeomDef *self);
extern void Sort__t10ApeTBinMap2ZUiZUi(ApeTBinMap *self);
extern void SetTexture__15AglMaterialBaseP10AglTexturei(AglMaterialBase *self, AglTexture *texture, int index);
extern void SetName__11ApeIDefBasePCcb(void *self, const char *name, int hash);

static __inline__ ApeGeomDef *FindInWorldMgr(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        unsigned int hash = *key;

        if (def->hash == hash) {
            return def;
        }
    }
    return 0;
}

static __inline__ ApeGeomDef *FindGeomDefByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->vtable = _vt$t12ApeTFreeList1Z10ApeGeomDef;
        list->field24 = 0;
        list->name = D_FE_001122D8;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
        mgr->list = list;
    }
    return FindInWorldMgr(mgr, key);
}

/* The loaded geometry definition with this name hash, or null. */
static __inline__ ApeGeomDef *FindGeomDef(unsigned int hash)
{
    HashKey key;

    key.hash = hash;
    return FindGeomDefByKey(&key.hash);
}

static __inline__ void CreateTextureList(AglTDeferredMgr *mgr)
{
    ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z10AglTexture;
    list->name = D_FE_00112328;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC8, count, 0, 0);
    mgr->list = list;
}

static __inline__ AglTexture *FindInTextureMgr(AglTDeferredMgr *mgr, const unsigned int *key)
{
    AglTexture *texture;

    for (texture = GetFirstObject__t12ApeTFreeList1Z10AglTexture(mgr->list); texture != 0;
         texture = GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(mgr->list, texture)) {
        if (texture->hash == *key) {
            return texture;
        }
    }
    return 0;
}

static __inline__ AglTexture *FindTextureByKey(const unsigned int *key)
{
    AglTDeferredMgr *mgr;
    AglTexture *texture;

    if (*key == 0) {
        return 0;
    }
    mgr = _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
    if (mgr->list == 0) {
        CreateTextureList(mgr);
    }
    texture = FindInTextureMgr(mgr, key);
    if (texture != 0) {
        texture = texture->refCount > 0 ? texture : 0;
    }
    return texture;
}

/* The live texture with this hash, or null when unknown or unreferenced. */
static __inline__ AglTexture *FindTexture(unsigned int hash)
{
    HashKey key;

    key.hash = hash;
    return FindTextureByKey(&key.hash);
}

static __inline__ unsigned char IsValid(const GeomTemplateArray *self, unsigned int index)
{
    return index < self->count;
}

static __inline__ GeomTemplate **At(const GeomTemplateArray *self, unsigned int index)
{
    return &self->items[index];
}

/* Iteration over the map through its current index. */
static __inline__ void First(ApeTBinMap *self)
{
    self->current = 0;
    Sort__t10ApeTBinMap2ZUiZUi(self);
}

static __inline__ unsigned char IsDone(const ApeTBinMap *self)
{
    return self->current >= self->count;
}

static __inline__ void Next(ApeTBinMap *self)
{
    if (self->current < self->count) {
        self->current++;
    }
}

static __inline__ unsigned int CurrentValue(ApeTBinMap *self)
{
    if (self->current < self->count) {
        Sort__t10ApeTBinMap2ZUiZUi(self);
        return self->items[self->current].value;
    }
    return 0;
}

static __inline__ unsigned int CurrentKey(const ApeTBinMap *self)
{
    return self->items[self->current].key;
}

static __inline__ GeomLod *Lod(ApeGeomDef *self, unsigned int index)
{
    return &self->lods[index];
}

/* The pointers held by the counted references of a part. */
static __inline__ AglMaterialBase *MaterialOf(AglMaterialBase *const *ref)
{
    return *ref;
}

static __inline__ AglSubMesh *SubMeshOf(AglSubMesh *const *ref)
{
    return *ref;
}

/* The material a part is drawn with: its own, or the one of its sub mesh. */
static __inline__ AglMaterialBase *PartMaterial(const Mesh *mesh, unsigned int index)
{
    if (MaterialOf(&mesh->parts[index].material) != 0) {
        return MaterialOf(&mesh->parts[index].material);
    }
    return SubMeshOf(&mesh->parts[index].subMesh)->material;
}

/* Puts the texture in every material slot that holds the one with the old hash. */
static __inline__ void ReplaceTexture(ApeGeomDef *geom, unsigned int oldHash, AglTexture *texture)
{
    if (texture != 0) {
        unsigned int level;

        for (level = 0; level < geom->numLods; level++) {
            unsigned int part;

            for (part = 0; part < Lod(geom, level)->mesh->numParts; part++) {
                AglMaterialBase *material = PartMaterial(Lod(geom, level)->mesh, part);
                unsigned int slot;

                for (slot = 0; slot < material->numTextures; slot++) {
                    if (material->textures[slot]->hash == oldHash) {
                        SetTexture__15AglMaterialBaseP10AglTexturei(material, texture, slot);
                    }
                }
            }
        }
    }
}

void ConstructGeomTemplates__12ApeLevelInstP11ApeLevelDef(ApeLevelInst *self, ApeLevelDef *def)
{
    unsigned int i;

    for (i = 0; IsValid(&def->geomTemplates, i); i++) {
        GeomTemplate *tmpl = *At(&def->geomTemplates, i);
        ApeGeomDef *geom = FindGeomDef(tmpl->geomHash);

        if (geom == 0) {
            return;
        }
        geom = Clone__10ApeGeomDef(geom);
        for (First(&tmpl->textures); !IsDone(&tmpl->textures); Next(&tmpl->textures)) {
            unsigned int newHash = CurrentValue(&tmpl->textures);

            ReplaceTexture(geom, CurrentKey(&tmpl->textures), FindTexture(newHash));
        }
        SetName__11ApeIDefBasePCcb(geom, tmpl->name, 1);
    }
}
