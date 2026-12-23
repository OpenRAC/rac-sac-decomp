/* SelectShader__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarpP11AglMaterialR22AglSubMeshRenderParams -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first pass of the material's shader. The second function takes the pass after
 * it for a skinned material drawn with a skin.
 */

/* The shader of a material, with the passes it can be drawn with. */
typedef struct AglShader {
    char pad_00[8];
    int *passes;                    /* 0x08 */
} AglShader;

typedef struct AglMaterialFlags {
    unsigned char skinned : 1;      /* 0x00 */
    unsigned char unk_00 : 7;
} AglMaterialFlags;

typedef struct AglMaterial {
    char pad_00[0x10];
    AglShader *shader;              /* 0x10 */
    char pad_14[0x3C];
    int unk_50 __attribute__((aligned(8)));     /* 0x50 */
    AglMaterialFlags flags;         /* 0x54 */
} AglMaterial;

static __inline__ int IsSkinned(const AglMaterial *material)
{
    return material->flags.skinned;
}

static __inline__ int *PassAt(const AglShader *shader, int index)
{
    return &shader->passes[index];
}

typedef struct AglSubMeshRenderParams {
    char pad_00[0x48];
    int *skin;                      /* 0x48 */
} AglSubMeshRenderParams;

int SelectShader__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarpP11AglMaterialR22AglSubMeshRenderParams(
    void *self, AglMaterial *material)
{
    return *PassAt(material->shader, 0);
}

int func_FE_0BF9F0(AglMaterial *material, AglSubMeshRenderParams *params)
{
    int pass = IsSkinned(material) && params->skin != 0;

    return *PassAt(material->shader, pass);
}
