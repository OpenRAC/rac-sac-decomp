/* SerializeCom__Q218Shader_TextureWarp28AglShaderProfile_TextureWarpP11AglMaterialRQ33IFF8Material6Header -- 920 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the settings of a texture warp material: its texture and its ten shader parameters.
 * The last two are angles in degrees, which older files leave out. Returns 0 when the texture
 * is not loaded.
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q218Shader_SAC_Skinned28AglShaderProfile_SAC_SkinnedP11AglMaterialRQ33IFF8Material6Header.c.
 */
typedef union union32 {
    unsigned int u;
    float f;
} union32;

typedef struct AglMaterial {
    char pad0[0x8C];
    union32 *shaderData;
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
    char pad8[0x4C];
    unsigned char version;
    char pad55[3];
    union32 params[10];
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

static __inline__ void SetShaderParam(AglMaterial *material, unsigned int index, union32 value)
{
    if (material->shaderData == 0) {
        material->shaderData = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 16);
    }
    material->shaderData[index] = value;
}

static __inline__ void SetShaderParamF(AglMaterial *material, unsigned int index, float value)
{
    union32 param;

    param.f = value;
    SetShaderParam(material, index, param);
}

int SerializeCom__Q218Shader_TextureWarp28AglShaderProfile_TextureWarpP11AglMaterialRQ33IFF8Material6Header(struct ShaderProfile *self, AglMaterial *material, MaterialHeader *header)
{
    AglTexture *texture = FindLiveTextureByHash(header->texture);

    if (texture != 0) {
        texture->vtbl->load((char *)texture + texture->vtbl->delta, 0, 0, 0);
        AddTexture__15AglMaterialBaseP10AglTexture(material, texture);
        SetShaderParam(material, 0, header->params[0]);
        SetShaderParam(material, 1, header->params[1]);
        SetShaderParam(material, 2, header->params[2]);
        SetShaderParam(material, 3, header->params[3]);
        SetShaderParam(material, 4, header->params[4]);
        SetShaderParam(material, 5, header->params[5]);
        SetShaderParam(material, 6, header->params[6]);
        SetShaderParam(material, 7, header->params[7]);
        if (header->version > 8) {
            header->params[8].f *= 0.0174532942f;
            SetShaderParam(material, 8, header->params[8]);
            header->params[9].f *= 0.0174532942f;
            SetShaderParam(material, 9, header->params[9]);
        } else {
            SetShaderParamF(material, 8, 0.0f);
            SetShaderParamF(material, 9, 0.0f);
        }
        return 1;
    }
    return 0;
}
