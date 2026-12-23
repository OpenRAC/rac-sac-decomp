/* GetLightParams__Q216Shader_SelfLight19AglShader_SelfLightR22AglSubMeshRenderParamsR5AVec4R5AVec3T2 -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the position, ambient colour and attenuation of the light a material
 * names. The name is looked up once, then the light itself is kept with the
 * parameters of the material. Without a light, neutral values are returned.
 */

typedef unsigned int u32;

typedef struct AVec3 {
    float x, y, z;
} AVec3;

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int field_24;                           /* 0x24 */
    int field_28, field_2C, field_30;
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

typedef struct ApeLightDef {
    char pad_00[0x60];
    u32 hash;                               /* 0x60 */
    char pad_64[0x1C];
    AVec3 pos;                              /* 0x80 */
    char pad_8C[4];
    float params[4];                        /* 0x90 */
} ApeLightDef;

/* One word of the parameter table of a material. */
typedef union ShaderParam {
    u32 hash;
    float value;
    ApeLightDef *light;
} ShaderParam;

typedef struct AglMaterialBase {
    char pad_00[0x8C];
    ShaderParam *shaderData;                /* 0x8C */
} AglMaterialBase;

typedef struct AglSubMeshRenderParams {
    char pad_00[0x44];
    AglMaterialBase *material;              /* 0x44 */
} AglSubMeshRenderParams;

extern ShaderParam _15AglMaterialBase$s_nullShaderParam;
extern WorldMgrRef _t12ApeTWorldMgr1Z11ApeLightDef$s_pInst;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z11ApeLightDef[];
extern const char D_FE_00136B18[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern ApeLightDef *GetFirstObject__t12ApeTFreeList1Z11ApeLightDef(ApeFreeList *list);
extern ApeLightDef *GetNextObject__t12ApeTFreeList1Z11ApeLightDefP11ApeLightDef(ApeFreeList *list, ApeLightDef *light);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z11ApeLightDef;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
}

/* The live light with this name, or null. The free list is created on first use. */
static __inline__ ApeLightDef *FindLight(WorldMgr *mgr, const u32 *hash)
{
    ApeLightDef *light;

    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00136B18);
        mgr->allocator = list;
    }
    for (light = GetFirstObject__t12ApeTFreeList1Z11ApeLightDef(mgr->allocator); light != 0;
         light = GetNextObject__t12ApeTFreeList1Z11ApeLightDefP11ApeLightDef(mgr->allocator, light)) {
        u32 wanted = *hash;

        if (light->hash == wanted) {
            return light;
        }
    }
    return 0;
}

static __inline__ ApeLightDef *FindLightByHash(u32 hash)
{
    return FindLight(_t12ApeTWorldMgr1Z11ApeLightDef$s_pInst.instance, &hash);
}

/* One parameter, or the shared null parameter when the material has no table. */
static __inline__ ShaderParam GetParam(const AglMaterialBase *material, int index)
{
    const ShaderParam *param;

    if (material->shaderData != 0) {
        param = &material->shaderData[index];
    } else {
        param = &_15AglMaterialBase$s_nullShaderParam;
    }
    return *param;
}

/* One parameter to write; the table is created on first use. */
static __inline__ void CreateParams(AglMaterialBase *material)
{
    if (material->shaderData == 0) {
        material->shaderData = _Alloc__6ApeMemUi10ApeMemPooli(12 * sizeof(ShaderParam), 0, 16);
    }
}

static __inline__ void SetHash(AglMaterialBase *material, int index, u32 hash)
{
    CreateParams(material);
    material->shaderData[index].hash = hash;
}

static __inline__ void SetLight(AglMaterialBase *material, int index, ApeLightDef *light)
{
    CreateParams(material);
    material->shaderData[index].light = light;
}

static __inline__ void SetVec3(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetVec4(AVec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void SetPoint(AVec4 *out, const AVec3 *point)
{
    SetVec4(out, point->x, point->y, point->z, 1.0f);
}

void GetLightParams__Q216Shader_SelfLight19AglShader_SelfLightR22AglSubMeshRenderParamsR5AVec4R5AVec3T2(
    void *self, AglSubMeshRenderParams *params, AVec4 *position, AVec3 *color, AVec4 *attenuation)
{
    AglMaterialBase *material = params->material;
    ApeLightDef *light;
    u32 hash = GetParam(material, 0).hash;

    if (hash != 0) {
        SetHash(material, 0, 0);
        light = FindLightByHash(hash);
        SetLight(material, 4, light);
    } else {
        light = GetParam(material, 4).light;
    }
    if (light != 0) {
        SetPoint(position, &light->pos);
        SetVec3(color, GetParam(material, 1).value, GetParam(material, 2).value, GetParam(material, 3).value);
        SetVec4(attenuation, light->params[1], light->params[2], light->params[3], light->params[0]);
    } else {
        SetVec4(position, 1.0f, 1.0f, 1.0f, 1.0f);
        SetVec3(color, 0.0f, 0.0f, 0.0f);
        SetVec4(attenuation, 1.0f, 0.0f, 0.0f, 1.0f);
    }
}
