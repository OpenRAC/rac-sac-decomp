/* Serialize__Q215Shader_Particle25AglShaderProfile_ParticleP11AglMaterialRQ33IFF8Material6Header -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the particle settings of the material header into the shader parameters
 * of the material, with a default for each setting the header does not hold.
 */

typedef union ShaderParam {
    float f;
    int i;
} ShaderParam;

typedef struct ShaderParams {
    ShaderParam value[4];
    char pad_10[0x20];
} ShaderParams;

typedef struct AglMaterial {
    char pad_00[0x8C];
    ShaderParams *params;                   /* 0x8C */
} AglMaterial;

typedef struct MaterialHeader {
    char pad_00[0x54];
    unsigned char paramCount;               /* 0x54 */
    char pad_55[3];
    float offsetX;                          /* 0x58 */
    float offsetY;                          /* 0x5C */
    int mode;                               /* 0x60 */
    unsigned int scale;                     /* 0x64 */
} MaterialHeader;

struct ShaderProfile;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ ShaderParams *GetParams(AglMaterial *material)
{
    if (material->params == 0) {
        material->params = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ShaderParams), 0, 16);
    }
    return material->params;
}

static __inline__ void SetParamFloat(AglMaterial *material, int index, float value)
{
    GetParams(material)->value[index].f = value;
}

static __inline__ void SetParamInt(AglMaterial *material, int index, int value)
{
    GetParams(material)->value[index].i = value;
}

int Serialize__Q215Shader_Particle25AglShaderProfile_ParticleP11AglMaterialRQ33IFF8Material6Header(struct ShaderProfile *self, AglMaterial *material, const MaterialHeader *header)
{
    SetParamFloat(material, 0, header->paramCount > 0 ? header->offsetX * -2.0f : 0.0f);
    SetParamFloat(material, 1, header->paramCount > 1 ? header->offsetY * -2.0f : 0.0f);
    SetParamInt(material, 2, header->paramCount > 2 ? header->mode : 0);
    SetParamFloat(material, 3, header->paramCount > 3 ? (float)header->scale : 1.0f);
    return 1;
}
