/* Serialize__Q217Shader_SAC_EnvMap27AglShaderProfile_SAC_EnvMapP11AglMaterialRQ33IFF8Material6Header -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the settings of an environment mapped material: its texture and the blending of its
 * second pass. Returns 0 when the texture is not loaded.
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q218Shader_SAC_Skinned28AglShaderProfile_SAC_SkinnedP11AglMaterialRQ33IFF8Material6Header.c.
 */

typedef struct AglRenderState {
    char pad0[0x16];
    unsigned short pass2Alpha;
    int more[6];
} AglRenderState;

typedef struct AglMaterial {
    char pad0[0x58];
    AglRenderState state;
    unsigned long pass2Blend : 4;
    unsigned long flags : 60;
} AglMaterial;

typedef struct TextureVtbl {
    char pad0[0x20];
    short delta;
    short index;
    void (*load)(void *self, int a, int b, int c);
} TextureVtbl;

typedef struct AglTexture {
    short refCount;
    char pad2[0xA];
    TextureVtbl *vtbl;
    char pad10[0x20];
    unsigned int hash;
} AglTexture;

typedef struct MaterialHeader {
    int pad0;
    unsigned int texture;
    char pad8[0x44];
    unsigned char blendMode;
} MaterialHeader;

struct ApeAllocator;
typedef struct ApeLList { char pad0[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];
    void *field24;
    char pad28[0xC];
    const char *name;
    void *vtable;
} ApeFreeList;

/* The deferred texture manager: a free list of textures created on first use. */
typedef struct TextureMgr {
    ApeFreeList *list;
    unsigned int count;
} TextureMgr;

struct ShaderProfile;
extern TextureMgr *_t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10AglTexture[];
extern const char D_FE_00136988[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(ApeFreeList *self);
extern AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(ApeFreeList *self, AglTexture *texture);
extern void AddTexture__15AglMaterialBaseP10AglTexture(AglMaterial *material, AglTexture *texture);
extern void SetPass2ALPHA__14AglRenderStateUi(AglRenderState *state, unsigned int alpha);

static __inline__ void CreateList(TextureMgr *mgr)
{
    ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_FE_00136988;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z10AglTexture;
    list->name = name;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC8, count, 0, 0);
    mgr->list = list;
}

static __inline__ AglTexture *FindInMgr(TextureMgr *mgr, const unsigned int *key)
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

/* The live texture with this hash, or null when it is unknown or unreferenced. */
static __inline__ AglTexture *FindLiveTexture(const unsigned int *key)
{
    TextureMgr *mgr;
    AglTexture *texture;

    if (*key == 0) {
        return 0;
    }
    mgr = _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
    if (mgr->list == 0) {
        CreateList(mgr);
    }
    texture = FindInMgr(mgr, key);
    if (texture != 0) {
        texture = texture->refCount > 0 ? texture : 0;
    }
    return texture;
}

static __inline__ AglTexture *FindLiveTextureByHash(unsigned int hash)
{
    unsigned int key = hash;

    return FindLiveTexture(&key);
}

static __inline__ void SetBlendAlpha(AglRenderState *state, unsigned int mode)
{
    unsigned long alpha;

    switch (mode) {
    case 0:
    case 1:
    default:
        alpha = 0x8000000064;
        break;
    case 2:
        alpha = 0x44;
        break;
    case 3:
        alpha = 0x48;
        break;
    case 4:
        alpha = 0x42;
        break;
    }
    SetPass2ALPHA__14AglRenderStateUi(state, alpha);
}

static __inline__ void SetPass2BlendMode(AglMaterial *material, unsigned int mode)
{
    material->pass2Blend = mode;
    SetBlendAlpha(&material->state, mode);
}

static __inline__ unsigned char SerializeBase(AglMaterial *material, const MaterialHeader *header)
{
    AglTexture *texture = FindLiveTextureByHash(header->texture);

    if (texture != 0) {
        texture->vtbl->load((char *)texture + texture->vtbl->delta, 0, 1, 0);
        AddTexture__15AglMaterialBaseP10AglTexture(material, texture);
        SetPass2BlendMode(material, header->blendMode == 2 ? 2 : 3);
        return 1;
    }
    return 0;
}

/* Sets the second pass's alpha equation to the one of the given blending. */
static __inline__ void SetPass2Alpha(AglMaterial *material, unsigned int mode)
{
    unsigned short alpha;

    switch (mode) {
    case 2:
    default:
        alpha = 0x54;
        break;
    case 3:
        alpha = 0x58;
        break;
    }
    material->state.pass2Alpha = alpha;
}

int Serialize__Q217Shader_SAC_EnvMap27AglShaderProfile_SAC_EnvMapP11AglMaterialRQ33IFF8Material6Header(struct ShaderProfile *self, AglMaterial *material, const MaterialHeader *header)
{
    if (!SerializeBase(material, header)) {
        return 0;
    }
    SetPass2Alpha(material, header->blendMode);
    return 1;
}
