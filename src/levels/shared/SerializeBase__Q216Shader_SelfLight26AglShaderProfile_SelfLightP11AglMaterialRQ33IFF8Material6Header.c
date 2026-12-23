/* SerializeBase__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the four self light settings of the material header into the shader
 * parameters of the material, which are allocated on first use.
 */

typedef struct ShaderParams {
    int value[4];
    char pad_10[0x20];
} ShaderParams;

typedef struct AglMaterial {
    char pad_00[0x8C];
    ShaderParams *params;                   /* 0x8C */
} AglMaterial;

typedef struct MaterialHeader {
    char pad_00[0x58];
    int value[4];                           /* 0x58 */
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

static __inline__ void SetParam(AglMaterial *material, int index, int value)
{
    GetParams(material)->value[index] = value;
}

int SerializeBase__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header(struct ShaderProfile *self, AglMaterial *material, const MaterialHeader *header)
{
    SetParam(material, 0, header->value[0]);
    SetParam(material, 1, header->value[1]);
    SetParam(material, 2, header->value[2]);
    SetParam(material, 3, header->value[3]);
    return 1;
}
