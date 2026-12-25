/* SelectShader__Q218Shader_SprParticle28AglShaderProfile_SprParticleP11AglMaterialR22AglSubMeshRenderParams -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the shader numbered by the third parameter of the material and records
 * that number in the render parameters.
 */

typedef struct AglShaderProfile {
    char pad_00[0x8];
    void **shaders;             /* 0x08 */
} AglShaderProfile;

typedef struct AglMaterial {
    char pad_00[0x10];
    AglShaderProfile *profile;  /* 0x10 */
    char pad_14[0x78];
    unsigned int *shaderData;   /* 0x8C */
} AglMaterial;

typedef struct AglSubMeshRenderParams {
    char pad_00[0x55];
    unsigned char shaderIndex;  /* 0x55 */
} AglSubMeshRenderParams;

extern unsigned int _15AglMaterialBase$s_nullShaderParam;

static __inline__ unsigned int *GetShaderParam(AglMaterial *self, unsigned int index)
{
    if (self->shaderData)
        return &self->shaderData[index];
    else
        return &_15AglMaterialBase$s_nullShaderParam;
}

static __inline__ void **GetShader(const AglShaderProfile *self, unsigned int index)
{
    return &self->shaders[index];
}

void *SelectShader__Q218Shader_SprParticle28AglShaderProfile_SprParticleP11AglMaterialR22AglSubMeshRenderParams(
    void *self, AglMaterial *material, AglSubMeshRenderParams *params)
{
    unsigned int index = *GetShaderParam(material, 2);

    params->shaderIndex = index;
    return *GetShader(material->profile, index);
}
