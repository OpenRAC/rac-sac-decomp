/* SelectShader__Q212Shader_Decal22AglShaderProfile_DecalP11AglMaterialR22AglSubMeshRenderParams -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the pass of a decal from the sub-mesh's second colour set and from its skin, and
 * notes in the parameters whether the skin is used.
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

typedef struct AglSubMesh {
    char pad_00[0x40];
    void *unk_40;                   /* 0x40 */
} AglSubMesh;

typedef struct AglSubMeshRenderParams {
    char pad_00[0x40];
    AglSubMesh *mesh;               /* 0x40 */
    AglMaterial *material;          /* 0x44 */
    int *skin;                      /* 0x48 */
    char pad_4C[9];
    unsigned char useSkin;          /* 0x55 */
} AglSubMeshRenderParams;

/* Truth value returned in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

static __inline__ Bool8 HasSkin(const AglSubMeshRenderParams *params)
{
    Bool8 result;

    result.value = IsSkinned(params->material) && params->skin != 0;
    return result;
}

int SelectShader__Q212Shader_Decal22AglShaderProfile_DecalP11AglMaterialR22AglSubMeshRenderParams(
    void *self, AglMaterial *material, AglSubMeshRenderParams *params)
{
    int pass = params->mesh->unk_40 != 0;

    params->useSkin = 0;
    if (HasSkin(params).value) {
        pass += *params->skin * 2;
        params->useSkin = 1;
    }
    return *PassAt(material->shader, pass);
}
