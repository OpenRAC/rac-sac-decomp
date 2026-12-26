/* MOBY_AnimateMobys__Ff -- 1412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives every visible object with a texture set of its own a model of its own: when the set has a number other than
 * zero, or a texture of set zero exists, the model definition is copied under a name that holds the number of the set,
 * or found again under that name, and the materials of the copy take the textures of the set. Before the objects of a
 * type are looked at, the update function of the type runs.
 *
 * As in the retail code, the answer of MOBY_IsTypePaused is not used, the name of the definition is asked for twice,
 * the search for the textures goes on with the next level of detail after one was found, and a new list first takes
 * the method table of its base class, which is replaced without being read.
 */

struct ApeAllocator;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];              /* 0x00 */
    void *field_24;                 /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const void *vtable;             /* 0x38 */
} ApeFreeList;

/* A name, as its hash. The class has a copy constructor of its own: SetAnimHash__11ApeIDefBaseG10ApeHashStr,
   which takes a name by value, gets the address of a copy. */
struct ApeHashStr {
    unsigned int hash;              /* 0x00 */

    ApeHashStr(unsigned int value) : hash(value) {}
    ApeHashStr(const ApeHashStr &other) : hash(other.hash) {}
    unsigned int Get() const { return hash; }
};

/* A manager whose free list is created on first use. */
typedef struct Mgr {
    ApeFreeList *list;              /* 0x00 */
    unsigned int count;             /* 0x04 */
} Mgr;

typedef struct AglTexture {
    short refCount;                 /* 0x00 */
    char pad_02[0x2E];
    unsigned int hash;              /* 0x30 */
} AglTexture;

typedef struct AglMaterial {
    char pad_00[0x24];
    unsigned int hash;              /* 0x24 */
    unsigned char textureCount;     /* 0x28 */
} AglMaterial;

typedef struct Template {
    char pad_00[0x10];
    AglMaterial *material;          /* 0x10 */
} Template;

typedef struct SubMesh {
    Template *source;               /* 0x00 */
    AglMaterial *material;          /* 0x04 */
} SubMesh;

typedef struct Mesh {
    char pad_000[0x10];
    SubMesh parts[32];              /* 0x010 */
    unsigned short partCount;       /* 0x110 */
} Mesh;

typedef struct Lod {
    Mesh *mesh;                     /* 0x00 */
    float distance;                 /* 0x04 */
} Lod;

typedef struct VtEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)(...);              /* 0x04 */
} VtEntry;

typedef struct ApeGeomDef {
    char pad_00[0xC];
    const VtEntry *vtable;          /* 0x0C */
    char pad_10[0x50];
    unsigned int id;                /* 0x60 */
    char pad_64[0xC];
    unsigned char lodCount;         /* 0x70 */
    char pad_71[0xB];
    Lod lods[1];                    /* 0x7C */
} ApeGeomDef;

typedef struct ApeGeomInstance {
    char pad_00[0xC];
    const VtEntry *vtable;          /* 0x0C */
    char pad_10[0xBC];
    ApeGeomDef *def;                /* 0xCC */
} ApeGeomInstance;

typedef struct Moby {
    char pad_00[0x47];
    unsigned char textureSet;       /* 0x47, the top bit once the model is chosen */
    void *model;                    /* 0x48 */
    ApeGeomInstance *geom;          /* 0x4C */
    char pad_50[0x14];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType MobyType;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
    char pad_40[0xC];
    void (*update)(MobyType *type); /* 0x4C */
} MobyClass;

struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    MobyClass *cls;                 /* 0x10 */
    char pad_14[0x28];
    int capacity;                   /* 0x3C */
    char pad_40[0xC];
    unsigned short liveCount;       /* 0x4C */
};

typedef struct UberBOG {
    char pad_00[0x34];
    MobyType *types;                /* 0x34 */
    int typeCount;                  /* 0x38 */
} UberBOG;

extern "C" UberBOG *G_UberBOG;
extern "C" Mgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern "C" Mgr *_t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern "C" unsigned char _vt$11ApeFreeList[];
extern "C" unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern "C" unsigned char _vt$t12ApeTFreeList1Z10AglTexture[];

/* "%s%d@" */
extern "C" const char D_L01_00298388[];

/* the name of the list of model definitions */
extern "C" const char D_L01_00298390[];

/* the name of the list of textures */
extern "C" const char D_L01_002983E0[];

extern "C" void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

extern "C" void Reset__8ApeLList(ApeLList *self);

extern "C" void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count,
                                                     struct ApeAllocator *allocator, int clear);

extern "C" ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern "C" ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(ApeFreeList *self, ApeGeomDef *def);
extern "C" AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(ApeFreeList *self);
extern "C" AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(ApeFreeList *self, AglTexture *texture);
extern "C" int MOBY_IsTypePaused__FPC8MobyType(const MobyType *type);
extern "C" void *LOADER_FindTextureSet__FUiUi(unsigned int material, unsigned int set);
extern "C" unsigned int Strlen__9ApeStringPCc(const char *text);
extern "C" char *Make__9ApeStringPCce(const char *format, ...);
extern "C" unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern "C" ApeGeomDef *Clone__10ApeGeomDef(ApeGeomDef *self);
extern "C" void SetName__11ApeIDefBasePCcb(ApeGeomDef *self, const char *name, int genHash);
extern "C" void SetTexture__15AglMaterialBaseP10AglTexturei(AglMaterial *self, AglTexture *texture, int index);

static __inline__ void CreateApeGeomDefList(Mgr *mgr)
{
    ApeFreeList *list = (ApeFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_L01_00298390;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field_24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z10ApeGeomDef;
    list->name = name;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
    mgr->list = list;
}

static __inline__ void CreateAglTextureList(Mgr *mgr)
{
    ApeFreeList *list = (ApeFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field_24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z10AglTexture;
    list->name = D_L01_002983E0;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC8, count, 0, 0);
    mgr->list = list;
}

static __inline__ ApeGeomDef *FindDefInMgr(Mgr *mgr, const ApeHashStr &key)
{
    ApeGeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        if (def->id == key.Get())
            return def;
    }
    return 0;
}

static __inline__ ApeGeomDef *FindGeomDef(const ApeHashStr &key)
{
    Mgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;

    if (mgr->list == 0)
        CreateApeGeomDefList(mgr);
    return FindDefInMgr(mgr, key);
}

static __inline__ AglTexture *FindTextureInMgr(Mgr *mgr, const ApeHashStr &key)
{
    AglTexture *texture;

    for (texture = GetFirstObject__t12ApeTFreeList1Z10AglTexture(mgr->list); texture != 0;
         texture = GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(mgr->list, texture)) {
        if (texture->hash == key.hash)
            return texture;
    }
    return 0;
}

/* The texture with this hash, or null when it is unknown or not in use. */
static __inline__ AglTexture *FindLiveTexture(const ApeHashStr &key)
{
    Mgr *mgr;
    AglTexture *texture;

    if (key.Get() == 0)
        return 0;
    mgr = _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
    if (mgr->list == 0)
        CreateAglTextureList(mgr);
    texture = FindTextureInMgr(mgr, key);
    if (texture != 0)
        texture = texture->refCount > 0 ? texture : 0;
    return texture;
}

static __inline__ const char *GetName(ApeGeomDef *def)
{
    const VtEntry *entry = &def->vtable[3];

    return ((const char *(*)(void *))entry->func)((char *)def + entry->delta);
}

static __inline__ void SetDef(ApeGeomInstance *geom, ApeGeomDef *def)
{
    const VtEntry *entry = &geom->vtable[9];

    entry->func((char *)geom + entry->delta, def);
}

static __inline__ Template *GetSource(const SubMesh *part)
{
    return part->source;
}

static __inline__ AglMaterial *GetOverride(const SubMesh *part)
{
    return part->material;
}

static __inline__ AglMaterial *GetMaterial(const Mesh *mesh, unsigned int part)
{
    return GetOverride(&mesh->parts[part]) != 0 ? GetOverride(&mesh->parts[part]) : GetSource(&mesh->parts[part])->material;
}

static __inline__ Mesh **GetMesh(ApeGeomDef *def, unsigned int lod)
{
    return &def->lods[lod].mesh;
}

static __inline__ int IsUnused(const Moby *moby)
{
    return !(moby->flags & 1);
}

extern "C" void MOBY_AnimateMobys__Ff(float dt)
{
    MobyType *type;
    MobyType *lastType;

    if (G_UberBOG == 0)
        return;
    type = G_UberBOG->types;
    lastType = type + G_UberBOG->typeCount;
    for (; type != lastType; type++) {
        MobyClass *cls = type->cls;
        Moby *moby;
        unsigned int live;
        Moby *last;

        if (cls->update != 0)
            cls->update(type);
        if (cls->flags & 0x100)
            continue;
        MOBY_IsTypePaused__FPC8MobyType(type);
        moby = type->mobys;
        last = moby + type->capacity;
        live = type->liveCount;
        for (; moby != last && live != 0; moby++) {
            ApeGeomInstance *geom;
            ApeGeomDef *def;
            const char *name;
            char *newName;
            unsigned int i;
            unsigned int j;
            int found;
            int length;
            ApeGeomDef *newDef;

            if (IsUnused(moby))
                continue;
            live--;
            if (moby->model == 0)
                continue;
            if (moby->flags & 0x800)
                continue;
            if ((moby->flags & 0x40020) == 0x20)
                continue;
            if (moby->textureSet & 0x80)
                continue;
            moby->textureSet |= 0x80;
            geom = moby->geom;
            if (geom == 0)
                continue;
            def = geom->def;
            if (def == 0)
                continue;
            found = 0;
            for (i = 0; i < def->lodCount; i++) {
                for (j = 0; j < (*GetMesh(def, i))->partCount; j++) {
                    if (LOADER_FindTextureSet__FUiUi(GetMaterial(*GetMesh(def, i), j)->hash, moby->textureSet & 0x7F)) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found && (moby->textureSet & 0x7F) == 0)
                continue;
            name = GetName(def);
            if (name == 0)
                continue;
            length = Strlen__9ApeStringPCc(name);
            if (length == 0 || name[length - 1] == '@')
                continue;
            newName = Make__9ApeStringPCce(D_L01_00298388, GetName(def), moby->textureSet & 0x7F);
            ApeHashStr hash(GenerateHash32__7ApeHashPCc(newName));

            newDef = FindGeomDef(hash);
            if (newDef != 0) {
                SetDef(moby->geom, newDef);
                continue;
            }
            def = Clone__10ApeGeomDef(def);
            SetDef(moby->geom, def);
            SetName__11ApeIDefBasePCcb(def, newName, 1);
            for (i = 0; i < def->lodCount; i++) {
                for (j = 0; j < (*GetMesh(def, i))->partCount; j++) {
                    AglMaterial *material = GetMaterial(*GetMesh(def, i), j);
                    unsigned int id = (unsigned int)LOADER_FindTextureSet__FUiUi(material->hash, moby->textureSet & 0x7F);

                    if (id != 0 && material->textureCount != 0) {
                        ApeHashStr textureHash(id);
                        AglTexture *texture = FindLiveTexture(textureHash);

                        if (texture != 0)
                            SetTexture__15AglMaterialBaseP10AglTexturei(material, texture, 0);
                    }
                }
            }
        }
    }
}
