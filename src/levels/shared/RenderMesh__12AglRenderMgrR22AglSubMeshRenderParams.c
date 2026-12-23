/* RenderMesh__12AglRenderMgrR22AglSubMeshRenderParams -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one sub-mesh: picks the shader, flushes the cached one when it
 * changes, binds the textures and render state of a new material, then lets
 * the shader render the mesh.
 */

typedef struct VTableEntry {
    short offset;                           /* 0x00 */
    short pad_02;                           /* 0x02 */
    void *(*fn)();                          /* 0x04 */
} VTableEntry;

typedef struct AglShaderVTableEntry {
    short offset;                           /* 0x00 */
    short pad_02;                           /* 0x02 */
    void (*fn)();                           /* 0x04 */
} AglShaderVTableEntry;

typedef struct AglShader {
    char pad_00[8];
    AglShaderVTableEntry *vtable;           /* 0x08 */
} AglShader;

typedef struct AglShaderProfile {
    char pad_00[8];
    AglShader **shaders;                    /* 0x08 */
    char pad_0C[0x1C - 0x0C];
    VTableEntry *vtable;                    /* 0x1C */
} AglShaderProfile;

typedef struct AglTexture {
    char pad_00[0x38];
    char texture[0x80];                     /* 0x38 AgxTexture */
    unsigned short minFilter;               /* 0xB8 */
    unsigned short magFilter;               /* 0xBA */
    unsigned short mipFilter;               /* 0xBC */
    unsigned short wrapS;                   /* 0xBE */
    unsigned short wrapT;                   /* 0xC0 */
} AglTexture;

typedef struct AglMaterialAnim AglMaterialAnim;

typedef struct AglMaterial {
    char pad_00[0x10];
    AglShaderProfile *profile;              /* 0x10 */
    AglTexture *textures[5];                /* 0x14 */
    unsigned char textureCount;             /* 0x28 */
    char pad_29[0x90 - 0x29];
    AglMaterialAnim *anim;                  /* 0x90 */
} AglMaterial;

typedef struct AglSubMeshRenderParams {
    char pad_00[0x44];
    AglMaterial *material;                  /* 0x44 */
} AglSubMeshRenderParams;

typedef struct AglRenderTarget {
    char pad_00[0xFC];
    AglShader *overrideShader;              /* 0xFC */
} AglRenderTarget;

struct RenderCache {
    AglMaterial *material;                  /* 0x00 */
    AglShader *shader;                      /* 0x04 */
    int unk_08;                             /* 0x08 */
};

extern AglRenderTarget *_12AglRenderMgr$s_pRenderTarget;
extern struct RenderCache D_FE_002264F0;
extern void Update__15AglMaterialAnim(AglMaterialAnim *anim);
extern void agxTextureSamplerSet__FiR10AgxTexture(int index, void *sampler);
extern void agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(int index, unsigned short minFilter,
                                                             unsigned short magFilter, unsigned short mipFilter);
extern void agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(int index, unsigned short wrapS, unsigned short wrapT);
extern void AddRenderState__9AglShaderP11AglMaterial(AglShader *self, AglMaterial *material);

/* Calls a virtual method on the object, adjusted by the entry's offset. */
#define VCALL(obj, index, args...) \
    ((obj)->vtable[index].fn((char *)(obj) + (obj)->vtable[index].offset, args))

void RenderMesh__12AglRenderMgrR22AglSubMeshRenderParams(AglSubMeshRenderParams *params)
{
    AglMaterial *material = params->material;
    AglShaderProfile *profile = material->profile;
    AglShader *selected;
    AglShader *shader;
    AglShader *stateShader;
    AglTexture *texture;
    int i;

    selected = VCALL(profile, 4, material, params);
    shader = _12AglRenderMgr$s_pRenderTarget->overrideShader;
    if (shader == 0) {
        shader = selected;
    }

    if (D_FE_002264F0.shader != shader) {
        if (D_FE_002264F0.shader != 0) {
            VCALL(D_FE_002264F0.shader, 4, 0);
        }
        D_FE_002264F0.shader = shader;
        D_FE_002264F0.material = 0;
        D_FE_002264F0.unk_08 = 0;
    }

    if (D_FE_002264F0.material != material) {
        D_FE_002264F0.material = material;
        if (material->anim != 0) {
            Update__15AglMaterialAnim(material->anim);
        }
        i = material->textureCount;
        while (i--) {
            texture = material->textures[i];
            if (texture != 0) {
                agxTextureSamplerSet__FiR10AgxTexture(i, texture->texture);
                agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(i, texture->minFilter, texture->magFilter,
                                                                 texture->mipFilter);
                agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(i, texture->wrapS, texture->wrapT);
            }
        }
        stateShader = shader;
        if (stateShader == 0) {
            stateShader = material->profile->shaders[0];
        }
        AddRenderState__9AglShaderP11AglMaterial(stateShader, material);
        VCALL(stateShader, 2, material);
    }
    VCALL(shader, 3, params);
}
