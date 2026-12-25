/* SelectShader__Q212Shader_Debug22AglShaderProfile_DebugP11AglMaterialR22AglSubMeshRenderParams -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the second shader of the profile for a mesh that has a matrix palette,
 * the first one for any other.
 */

typedef struct AglShaderProfile {
    char pad_00[0x8];
    void **shaders;             /* 0x08 */
} AglShaderProfile;

typedef struct AglMaterial {
    char pad_00[0x10];
    AglShaderProfile *profile;  /* 0x10 */
} AglMaterial;

typedef struct AglSubMesh {
    char pad_00[0x40];
    void *palette;              /* 0x40 */
} AglSubMesh;

typedef struct AglSubMeshRenderParams {
    char pad_00[0x40];
    AglSubMesh *mesh;           /* 0x40 */
} AglSubMeshRenderParams;

static __inline__ void **GetShader(const AglShaderProfile *self, unsigned int index)
{
    return &self->shaders[index];
}

void *SelectShader__Q212Shader_Debug22AglShaderProfile_DebugP11AglMaterialR22AglSubMeshRenderParams(
    void *self, AglMaterial *material, AglSubMeshRenderParams *params)
{
    return *GetShader(material->profile, params->mesh->palette != 0);
}
