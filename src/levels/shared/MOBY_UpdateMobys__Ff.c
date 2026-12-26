/* MOBY_UpdateMobys__Ff -- 3016 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates every moby of every type once per frame. A type may update as a whole first. Mobys
 * that are active and close enough run their update function, take the textures of their texture
 * set (cloning the geometry the first time a set is used), and pass their matrix, color and
 * visibility on to their model. Destroyed mobys are hidden and, when asked for, freed.
 * When a scale is reset to one, the retail code still compares it with one to set the scale flag.
 * As in the retail code, the fourth components of the local matrix rows, and of the scale measured from
 * them, are never set, but they are copied to the model with the others; and the draw mask, the
 * complement of a 16-bit number, is tested although it is never zero. When the free list of the
 * geometry definitions or of the textures is created, the method table of its base class is stored
 * first and then replaced without being read.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

/* Four rows of three floats, each padded to 16 bytes. */
typedef struct MATRIX43 {
    float m[4][4];
} MATRIX43;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long long flags;       /* 0xA0 */
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ Bool8 IsNear(float a, float b, float tolerance)
{
    Bool8 near;

    near.value = EeAbs(a - b) < tolerance;
    return near;
}

static __inline__ Bool8 AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value
        && IsNear(a->v.z, b->v.z, tolerance).value;
    return near;
}

static __inline__ void SetFlag(unsigned long long *flags, int bit, unsigned long long on)
{
    unsigned long long old = *flags;

    *flags = (old & ~(1ULL << bit)) | on << bit;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *mtx)
{
    CopyMatrix(&object->mtx, mtx);
    Dirty__6ApeObj(object);
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const float *row)
{
    AVec3_Set(v, row[0], row[1], row[2]);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i];
}

static __inline__ const float *SourceRow(const MATRIX43 *m, int i)
{
    return m->m[i];
}

/* A plain matrix as an aligned one. */
static __inline__ void AMtx_FromMatrix43(AMtx *m, const MATRIX43 *src)
{
    AVec3_FromRow(Row(m, 0), SourceRow(src, 0));
    AVec3_FromRow(Row(m, 1), SourceRow(src, 1));
    AVec3_FromRow(Row(m, 2), SourceRow(src, 2));
    AVec3_FromRow(Row(m, 3), SourceRow(src, 3));
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* Gives the model the matrix, its scale kept apart from its axes. */
static __inline__ void Object_SetScaledMatrix(ApeObj *object, const MATRIX43 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix43(&tmp, src);
    CopyMatrix(&m, &tmp);
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        Object_SetScale(object, &scale);
    else if (object->def->typeId == 0x6B11F90E)
        Object_SetScale(object, &_10AVec3Const$ONE);
    Object_SetMatrix(object, &m);
}

struct MobyType;
struct GeomDef;

typedef struct Rgba {
    unsigned char c[4];
} Rgba;

typedef struct ObjectVtbl {
    char pad_00[0x48];
    short setGeomDelta;             /* 0x48 */
    short setGeomIndex;
    void (*setGeom)(void *self, struct GeomDef *def); /* 0x4C */
} ObjectVtbl;

typedef struct Moby {
    MATRIX43 mtx;                   /* 0x00 */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char textureSet;       /* 0x47 */
    void *anim;                     /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[0x14];
    int flags;                      /* 0x64 */
    float alpha;                    /* 0x68 */
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char updateRadius;     /* 0x76 */
    char pad_77[9];
} Moby;

/* 0x80 */
typedef struct MobyClass {
    char pad_00[0x3C];
    int flags;                      /* 0x3C */
    char pad_40[8];
    void (*update)(struct MobyType *type); /* 0x48 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    MobyClass *collision;           /* 0x10 */
    char pad_14[8];
    void (*update)(Moby *moby, float dt); /* 0x1C */
    char pad_20[0x1C];
    int maxCount;                   /* 0x3C */
    char pad_40[0xC];
    unsigned short count;           /* 0x4C */
    unsigned short spawnedCount;    /* 0x4E */
} MobyType;

/* 0x50 */
typedef struct LevelData {
    char pad_00[0x34];
    MobyType *types;                /* 0x34 */
    int typeCount;                  /* 0x38 */
} LevelData;

typedef struct Material {
    char pad_00[0x24];
    unsigned int textureHash;       /* 0x24 */
    unsigned char textureCount;     /* 0x28 */
} Material;

typedef struct MaterialRef {
    char pad_00[0x10];
    Material *material;             /* 0x10 */
} MaterialRef;

typedef struct MeshMaterial {
    MaterialRef *shared;            /* 0x00 */
    Material *own;                  /* 0x04 */
} MeshMaterial;

typedef struct Mesh {
    char pad_000[0x10];
    MeshMaterial materials[32];     /* 0x010 */
    unsigned short materialCount;   /* 0x110 */
} Mesh;

typedef struct MeshRef {
    Mesh *mesh;                     /* 0x00 */
    int unknown;
} MeshRef;

typedef struct GeomDefVtbl {
    char pad_00[0x18];
    short getNameDelta;             /* 0x18 */
    short getNameIndex;
    const char *(*getName)(void *self); /* 0x1C */
} GeomDefVtbl;

typedef struct GeomDef {
    char pad_00[0xC];
    GeomDefVtbl *vtbl;              /* 0x0C */
    char pad_10[0x50];
    unsigned int hash;              /* 0x60 */
    char pad_64[0xC];
    unsigned char meshCount;        /* 0x70 */
    char pad_71[0xB];
    MeshRef meshes[1];              /* 0x7C */
} GeomDef;

typedef struct ObjectView {
    char pad_00[0xC];
    ObjectVtbl *vtbl;               /* 0x0C */
    char pad_10[0xBC];
    GeomDef *def;                   /* 0xCC */
    char pad_D0[0x48];
    int drawMask;                   /* 0x118 */
    char pad_11C[0x14];
    Rgba color;                     /* 0x130 */
} ObjectView;

typedef struct AglTexture {
    short refCount;                 /* 0x00 */
    char pad_02[0x2E];
    unsigned int hash;              /* 0x30 */
} AglTexture;

struct ApeLList {
    char pad_00[0xC];
};

struct ApeFreeList {
    struct ApeLList lists[3];       /* 0x00 */
    void *first;                    /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    void *vtable;                   /* 0x38 */
};

struct ApeMgr {
    struct ApeFreeList *list;       /* 0x00 */
    unsigned int count;             /* 0x04 */
};

struct ApeAllocator;
extern LevelData *G_UberBOG;

typedef struct Counter {
    int value;
} Counter;

extern const char D_L01_00298390[];
extern const char D_L01_002983E0[];
extern const char D_L01_00298388[];
extern Counter D_L01_00321FFC;
extern Counter D_L01_003220C0;
extern Counter D_L01_00322348;
extern struct ApeMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern struct ApeMgr *_t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern unsigned char _vt$t12ApeTFreeList1Z10AglTexture[];
extern void func_L01_05DED8(void);
extern void GAMETARGET_GetTargetPos__FP4VEC3(VEC3 *pos);
extern int MOBY_IsTypePaused__FPC8MobyType(const MobyType *type);
extern unsigned int LOADER_FindTextureSet__FUiUi(unsigned int hash, unsigned int set);
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(struct ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(struct ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern GeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(struct ApeFreeList *self);
extern GeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(struct ApeFreeList *self, GeomDef *def);
extern AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(struct ApeFreeList *self);
extern AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(struct ApeFreeList *self, AglTexture *texture);
extern GeomDef *Clone__10ApeGeomDef(GeomDef *self);
extern void SetName__11ApeIDefBasePCcb(GeomDef *self, const char *name, int genHash);
extern void SetTexture__15AglMaterialBaseP10AglTexturei(Material *self, AglTexture *texture, int index);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void MOBY_SetDestroyed__FP4MobyUi(Moby *moby, unsigned int destroyed);
extern void MOBY_DestroyMobyFinal__FP4Mobyb(Moby *moby, int final);

/* The search key of a lookup, kept on the stack. */
typedef struct NameKey {
    unsigned int hash;              /* 0x00 */
    int unknown;
} NameKey;

static __inline__ GeomDef *FindInGeomDefs(struct ApeMgr *mgr, const NameKey *key)
{
    GeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        unsigned int hash = key->hash;

        if (def->hash == hash)
            return def;
    }
    return 0;
}

static __inline__ GeomDef *FindGeomDefByKey(const NameKey *key)
{
    struct ApeMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;

    if (mgr->list == 0) {
        struct ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        const char *name = D_L01_00298390;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->name = name;
        list->first = 0;
        list->vtable = _vt$t12ApeTFreeList1Z10ApeGeomDef;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
        mgr->list = list;
    }
    return FindInGeomDefs(mgr, key);
}

static __inline__ AglTexture *FindInTextures(struct ApeMgr *mgr, const NameKey *key)
{
    AglTexture *texture;

    for (texture = GetFirstObject__t12ApeTFreeList1Z10AglTexture(mgr->list); texture != 0;
         texture = GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(mgr->list, texture)) {
        if (texture->hash == key->hash)
            return texture;
    }
    return 0;
}

static __inline__ AglTexture *FindTextureByKey(const NameKey *key)
{
    struct ApeMgr *mgr;
    AglTexture *texture;

    if (key->hash == 0)
        return 0;
    mgr = _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
    if (mgr->list == 0) {
        struct ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->first = 0;
        list->vtable = _vt$t12ApeTFreeList1Z10AglTexture;
        list->name = D_L01_002983E0;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC8, count, 0, 0);
        mgr->list = list;
    }
    texture = FindInTextures(mgr, key);
    if (texture != 0)
        texture = texture->refCount > 0 ? texture : 0;
    return texture;
}

static __inline__ MeshRef *GetMeshRef(GeomDef *def, unsigned int i)
{
    return &def->meshes[i];
}

static __inline__ unsigned int GetTextureSet(const Moby *moby)
{
    unsigned int set = moby->textureSet;

    return set & 0x7F;
}

static __inline__ int IsSetDone(const Moby *moby)
{
    int set = moby->textureSet;
    return set & 0x80;
}

/* The pointers held by the counted references of a mesh. */
static __inline__ Material *MaterialOf(Material *const *ref)
{
    return *ref;
}

static __inline__ MaterialRef *SharedOf(MaterialRef *const *ref)
{
    return *ref;
}

/* The material a part is drawn with: its own, or the shared one. */
static __inline__ Material *GetMaterial(const Mesh *mesh, unsigned int i)
{
    if (MaterialOf(&mesh->materials[i].own) != 0)
        return MaterialOf(&mesh->materials[i].own);
    return SharedOf(&mesh->materials[i].shared)->material;
}

static __inline__ const char *GetName(GeomDef *def)
{
    return def->vtbl->getName((char *)def + def->vtbl->getNameDelta);
}

static __inline__ void SetGeom(ApeObj *object, GeomDef *def)
{
    ObjectVtbl *vtbl = ((ObjectView *)object)->vtbl;

    vtbl->setGeom((char *)object + vtbl->setGeomDelta, def);
}

static __inline__ float SqrDist(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void UnpackColor(Rgba *c, unsigned int color)
{
    c->c[0] = color;
    c->c[1] = color >> 8;
    c->c[2] = color >> 16;
    c->c[3] = color >> 24;
}

static __inline__ void Moby_SetObjectColor(Moby *moby, Rgba color)
{
    ((ObjectView *)moby->object)->color = color;
}

void MOBY_UpdateMobys__Ff(float dt)
{
    VEC3 target;
    MobyType *type;
    MobyType *typeEnd;

    if (G_UberBOG == 0)
        return;
    func_L01_05DED8();
    GAMETARGET_GetTargetPos__FP4VEC3(&target);
    D_L01_00321FFC.value = 0;
    D_L01_003220C0.value = 0;
    D_L01_00322348.value = 0;
    type = G_UberBOG->types;
    typeEnd = type + G_UberBOG->typeCount;
    for (; type != typeEnd; type++) {
        MobyClass *cls = type->collision;
        int left;
        int paused;
        Moby *moby;
        Moby *end;

        if (cls->update != 0)
            cls->update(type);
        if (cls->flags & 0x80)
            continue;
        left = type->count + type->spawnedCount;
        if (left == 0)
            continue;
        paused = MOBY_IsTypePaused__FPC8MobyType(type) ? 0x10 : 0;
        moby = type->mobys;
        end = moby + type->maxCount;
        for (; moby != end; moby++) {
            int flags = moby->flags | paused;

            if (flags & 1) {
                if (moby->updateRadius == 0
                    || !(SqrDist((VEC3 *)moby->mtx.m[3], &target) > (float)(moby->updateRadius * moby->updateRadius))) {
                    if (!(flags & 0x10)) {
                        type->update(moby, dt);
                        if (moby->object != 0) {
                            if (!IsSetDone(moby)) {
                                GeomDef *def;
                                int found = 0;
                                unsigned int i, j;

                                moby->textureSet |= 0x80;
                                def = ((ObjectView *)moby->object)->def;
                                if (def == 0)
                                    continue;
                                for (i = 0; i < def->meshCount; i++) {
                                    for (j = 0; j < GetMeshRef(def, i)->mesh->materialCount; j++) {
                                        if (LOADER_FindTextureSet__FUiUi(GetMaterial(GetMeshRef(def, i)->mesh, j)->textureHash, GetTextureSet(moby)))
                                            found = 1;
                                    }
                                }
                                if (found || (GetTextureSet(moby))) {
                                    const char *name = GetName(def);
                                    unsigned int length;

                                    if (name == 0)
                                        continue;
                                    length = Strlen__9ApeStringPCc(name);
                                    if (length == 0)
                                        continue;
                                    if (name[length - 1] != '@') {
                                        const char *newName = Make__9ApeStringPCce(D_L01_00298388, GetName(def), GetTextureSet(moby));
                                        NameKey key;
                                        GeomDef *made;

                                        key.hash = GenerateHash32__7ApeHashPCc(newName);
                                        made = FindGeomDefByKey(&key);

                                        if (made != 0) {
                                            SetGeom(moby->object, made);
                                        } else {
                                            def = Clone__10ApeGeomDef(def);
                                            SetGeom(moby->object, def);
                                            SetName__11ApeIDefBasePCcb(def, newName, 1);
                                            for (i = 0; i < def->meshCount; i++) {
                                                for (j = 0; j < GetMeshRef(def, i)->mesh->materialCount; j++) {
                                                    Material *material = GetMaterial(GetMeshRef(def, i)->mesh, j);
                                                    unsigned int hash = LOADER_FindTextureSet__FUiUi(material->textureHash, GetTextureSet(moby));

                                                    if (hash != 0 && material->textureCount != 0)
                                                        {
                                                        NameKey textureKey;
                                                        AglTexture *texture;

                                                        textureKey.hash = hash;
                                                        texture = FindTextureByKey(&textureKey);
                                                        if (texture != 0)
                                                            SetTexture__15AglMaterialBaseP10AglTexturei(material, texture, 0);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    continue;
                                }
                            }
                            if (!(moby->flags & 0x2000000)) {
                                ApeObj *object = moby->object;

                                if (object != 0)
                                    Object_SetScaledMatrix(object, &moby->mtx);
                            }
                            {
                                Rgba color;

                                UnpackColor(&color, moby->color);
                                Moby_SetObjectColor(moby, color);
                            }
                            {
                                int mask = ~moby->drawFlags;

                                if (mask != 0)
                                    ((ObjectView *)moby->object)->drawMask = mask;
                            }
                        } else {
                            goto next;
                        }
                    }
                    if (moby->object != 0) {
                        SetVisible__6ApeObjbT1(moby->object, !((flags >> 5) & 1), 0);
                        if (moby->flags & 0x4000000)
                            SetVisible__6ApeObjbT1(moby->object, (moby->flags >> 25) & 1, 0);
                    }
                }
next:
                if (--left == 0)
                    break;
            } else {
                if (moby->object != 0)
                    SetVisible__6ApeObjbT1(moby->object, 0, 0);
                if (flags & 6) {
                    MOBY_SetDestroyed__FP4MobyUi(moby, (((unsigned int)moby->flags >> 1) & 3) - 1);
                    if (!(moby->flags & 6))
                        MOBY_DestroyMobyFinal__FP4Mobyb(moby, 1);
                    if (--left == 0)
                        break;
                }
            }
        }
    }
}
