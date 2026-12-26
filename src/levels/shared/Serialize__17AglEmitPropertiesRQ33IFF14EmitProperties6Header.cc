/* Serialize__17AglEmitPropertiesRQ33IFF14EmitProperties6Header -- 1112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the emitter properties from the header of the file: rates, lifetimes and the four
 * ratios (kept between 0 and 0.75), then the object to draw. That is a material, found by its
 * hash or replaced by a new additive one with the default texture, or the first mesh of a
 * topology found the same way.
 *
 * Type 2 has no object to draw: the source keeps an empty case for it, whose comparison is still in
 * the retail code. When the free list of the materials or of the topologies is created, the retail
 * code also stores the method table of its base class first and then replaces it without reading it.
 */

/* A search key kept on the stack. */
typedef struct ApeHashStr {
    unsigned int hash;                      /* 0x00 */
} __attribute__((aligned(16))) ApeHashStr;

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const void *vtable;                     /* 0x38 */
} ApeFreeList;

typedef struct AglTDeferredMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} AglTDeferredMgr;

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    unsigned long long bits;                /* 0x08: bit 0 = depth write, then the depth test */
    unsigned long long alpha;               /* 0x10 */
    unsigned long long unk_18;              /* 0x18 */
    unsigned long long test;                /* 0x20 */
} RenderState;

typedef struct AglMaterial {
    short refCount;                         /* 0x00 */
    char pad_02[0x22];
    unsigned int hash;                      /* 0x24 */
    char pad_28[0x30];
    RenderState state;                      /* 0x58 */
} AglMaterial;

typedef struct AglSubMesh AglSubMesh;
typedef struct AglTexture AglTexture;

typedef struct AglTopology {
    short refCount;                         /* 0x00 */
    char pad_02[0xE];
    AglSubMesh *subMesh;                    /* 0x10 */
    char pad_14[0x11C];
    unsigned int hash;                      /* 0x130 */
} AglTopology;

typedef struct EmitHeader {
    float unk_00;                           /* 0x00 */
    float unk_04;                           /* 0x04 */
    float unk_08;                           /* 0x08 */
    unsigned int renderHash;                /* 0x0C */
    unsigned char renderType;               /* 0x10 */
    unsigned char flags;                    /* 0x11 */
    unsigned char unk_12;                   /* 0x12 */
    unsigned char unk_13;                   /* 0x13 */
    float unk_14[3];                        /* 0x14 */
    float unk_20;                           /* 0x20 */
    float unk_24;                           /* 0x24 */
    float unk_28;                           /* 0x28 */
    float unk_2C;                           /* 0x2C */
    float unk_30;                           /* 0x30 */
    float unk_34;                           /* 0x34 */
} EmitHeader;

typedef struct AglEmitProperties {
    int unk_00;                             /* 0x00 */
    float unk_04;                           /* 0x04 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    float unk_10;                           /* 0x10 */
    float unk_14;                           /* 0x14 */
    float unk_18;                           /* 0x18 */
    float unk_1C;                           /* 0x1C */
    float unk_20;                           /* 0x20 */
    short maxParticles;                     /* 0x24 */
    unsigned int flag16 : 1;                /* 0x26 */
    unsigned int flag17 : 1;
    unsigned int flag18 : 1;
    unsigned char unk_27;                   /* 0x27 */
    unsigned char unk_28;                   /* 0x28 */
    float unk_2C[3];                        /* 0x2C */
    float unk_38;                           /* 0x38 */
} AglEmitProperties;

extern "C" AglTDeferredMgr *_t15AglTDeferredMgr1Z11AglMaterial$s_pInst;
extern "C" AglTDeferredMgr *_t15AglTDeferredMgr1Z11AglTopology$s_pInst;
extern "C" unsigned char _vt$11ApeFreeList[];
extern "C" unsigned char _vt$t12ApeTFreeList1Z11AglMaterial[];
extern "C" unsigned char _vt$t12ApeTFreeList1Z11AglTopology[];
extern "C" const char D_FE_00128C00[];
extern "C" const char D_FE_00129180[];
extern "C" const char D_FE_001296D0[];
extern "C" const char D_FE_001296F8[];
extern "C" void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern "C" void Reset__8ApeLList(ApeLList *self);
extern "C" void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern "C" AglMaterial *GetFirstObject__t12ApeTFreeList1Z11AglMaterial(ApeFreeList *self);
extern "C" AglMaterial *GetNextObject__t12ApeTFreeList1Z11AglMaterialP11AglMaterial(ApeFreeList *self, AglMaterial *object);
extern "C" AglTopology *GetFirstObject__t12ApeTFreeList1Z11AglTopology(ApeFreeList *self);
extern "C" AglTopology *GetNextObject__t12ApeTFreeList1Z11AglTopologyP11AglTopology(ApeFreeList *self, AglTopology *object);
extern "C" void Warn__6ApeLogPCce(const char *format, ...);
extern "C" unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern "C" AglMaterial *Create__14AglMaterialMgrRC10ApeHashStr(const ApeHashStr *key);
extern "C" void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(RenderState *state, int mode);
extern "C" unsigned int GetPass2ALPHA__C14AglRenderState(const RenderState *state);
extern "C" void SetPass2ALPHA__14AglRenderStateUi(RenderState *state, unsigned int value);
extern "C" AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);
extern "C" void AddTexture__15AglMaterialBaseP10AglTexture(AglMaterial *self, AglTexture *texture);
extern "C" void SetRenderObj__17AglEmitPropertiesP11AglMaterial(AglEmitProperties *self, AglMaterial *material);
extern "C" void SetRenderObj__17AglEmitPropertiesP10AglSubMesh(AglEmitProperties *self, AglSubMesh *subMesh);

static __inline__ float Clamp(float v, float lo, float hi)
{
    v = v <? hi;
    v = v >? lo;
    return v;
}

static __inline__ int AtLeastOne(int a)
{
    int m = 1;

    if (a >= 1) {
        m = a;
    }
    return m;
}

static __inline__ void CreateMaterialList(AglTDeferredMgr *mgr)
{
    ApeFreeList *list = (ApeFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_FE_00128C00;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z11AglMaterial;
    list->name = name;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
    mgr->list = list;
}

static __inline__ void CreateTopologyList(AglTDeferredMgr *mgr)
{
    ApeFreeList *list = (ApeFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_FE_00129180;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z11AglTopology;
    list->name = name;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x140, count, 0, 0);
    mgr->list = list;
}

static __inline__ AglMaterial *FindInMaterials(AglTDeferredMgr *mgr, const ApeHashStr *key)
{
    AglMaterial *material;

    for (material = GetFirstObject__t12ApeTFreeList1Z11AglMaterial(mgr->list); material != 0;
    material = GetNextObject__t12ApeTFreeList1Z11AglMaterialP11AglMaterial(mgr->list, material)) {
        if (material->hash == key->hash) {
            return material;
        }
    }
    return 0;
}

static __inline__ AglTopology *FindInTopologies(AglTDeferredMgr *mgr, const ApeHashStr *key)
{
    AglTopology *topology;

    for (topology = GetFirstObject__t12ApeTFreeList1Z11AglTopology(mgr->list); topology != 0;
    topology = GetNextObject__t12ApeTFreeList1Z11AglTopologyP11AglTopology(mgr->list, topology)) {
        if (topology->hash == key->hash) {
            return topology;
        }
    }
    return 0;
}

static __inline__ AglMaterial *FindLiveMaterial(AglTDeferredMgr *mgr, const ApeHashStr *key)
{
    AglMaterial *material = FindInMaterials(mgr, key);

    if (material != 0) {
        material = material->refCount > 0 ? material : 0;
    }
    return material;
}

static __inline__ AglMaterial *FindMaterialByKey(const ApeHashStr *key)
{
    AglTDeferredMgr *mgr;

    mgr = _t15AglTDeferredMgr1Z11AglMaterial$s_pInst;
    if (mgr->list == 0) {
        CreateMaterialList(mgr);
    }
    return FindLiveMaterial(mgr, key);
}

/* The live topology with this hash, or null. */
static __inline__ AglTopology *FindTopologyByKey(const ApeHashStr *key)
{
    AglTDeferredMgr *mgr;
    AglTopology *topology;

    if (key->hash == 0) {
        return 0;
    }
    mgr = _t15AglTDeferredMgr1Z11AglTopology$s_pInst;
    if (mgr->list == 0) {
        CreateTopologyList(mgr);
    }
    topology = FindInTopologies(mgr, key);
    if (topology != 0) {
        topology = topology->refCount > 0 ? topology : 0;
    }
    return topology;
}

static __inline__ AglTopology *FindTopology(unsigned int hash)
{
    ApeHashStr key;

    key.hash = hash;
    return FindTopologyByKey(&key);
}

static __inline__ AglMaterial *CreateMaterial(const char *name)
{
    ApeHashStr key;

    key.hash = GenerateHash32__7ApeHashPCc(name);
    return Create__14AglMaterialMgrRC10ApeHashStr(&key);
}

static __inline__ void SetDepthTest(RenderState *state, int test)
{
    state->test = 0x11001 | (unsigned long long)(test & 0xFFFF) << 17;
}

static __inline__ void DisableDepthWrite(RenderState *state)
{
    state->bits &= ~1ULL;
    SetDepthTest(state, state->bits >> 1);
}

static __inline__ void SetAlpha(RenderState *state, unsigned long long alpha)
{
    unsigned int pass2 = GetPass2ALPHA__C14AglRenderState(state);

    state->alpha = alpha;
    SetPass2ALPHA__14AglRenderStateUi(state, pass2);
}

extern "C" void Serialize__17AglEmitPropertiesRQ33IFF14EmitProperties6Header(AglEmitProperties *self, EmitHeader *header)
{
    self->unk_04 = header->unk_00;
    self->unk_08 = Clamp(header->unk_04, 0.0f, 0.75f);
    self->unk_0C = header->unk_08;
    self->unk_10 = Clamp(header->unk_24, 0.0f, 0.75f);
    self->maxParticles = AtLeastOne((int)(self->unk_0C * self->unk_04));
    self->unk_14 = header->unk_28;
    self->unk_18 = Clamp(header->unk_2C, 0.0f, 0.75f);
    self->unk_1C = header->unk_30;
    self->unk_20 = Clamp(header->unk_34, 0.0f, 0.75f);

    switch (header->renderType) {
    case 0: {
        AglMaterial *material;

        {
            ApeHashStr key;
            const ApeHashStr *ref = &key;

            key.hash = header->renderHash;
            if (ref->hash == 0) {
                material = 0;
            } else {
                material = FindMaterialByKey(ref);
            }
        }
        if (material == 0) {
            RenderState *state;

            Warn__6ApeLogPCce(D_FE_001296D0, header->renderHash);
            material = CreateMaterial(D_FE_001296F8);
            state = &material->state;
            SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, 3);
            SetAlpha(state, 0x48);
            DisableDepthWrite(state);
            AddTexture__15AglMaterialBaseP10AglTexture(material, GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0));
        }
        SetRenderObj__17AglEmitPropertiesP11AglMaterial(self, material);
        break;
    }
    case 1:
        SetRenderObj__17AglEmitPropertiesP10AglSubMesh(self, FindTopology(header->renderHash)->subMesh);
        break;
    case 2:
        break;
    }
    self->flag17 = header->flags >> 3;
    self->flag16 = header->flags >> 2;
    self->flag18 = header->flags >> 5;
    self->unk_2C[0] = -header->unk_14[0];
    self->unk_2C[1] = -header->unk_14[1];
    self->unk_2C[2] = -header->unk_14[2];
    self->unk_38 = header->unk_20 >? 1.0f;
    self->unk_27 = header->unk_12;
    self->unk_28 = header->unk_13;
}
