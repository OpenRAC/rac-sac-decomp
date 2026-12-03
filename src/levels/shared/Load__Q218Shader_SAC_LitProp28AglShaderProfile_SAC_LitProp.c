/* Allocate a shader and append it to the profile's array. */

struct Shader;
struct ShaderArray {
    struct Shader **items;
    unsigned short count;
    unsigned short capacity;
};

struct ShaderProfile {
    unsigned char prefix[8];
    struct ShaderArray shaders;
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern struct Shader *__Q218Shader_SAC_LitProp21AglShader_SAC_LitPropPCcT1(
    struct Shader *self, const char *name, const char *variant);
extern int Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(
    struct ShaderArray *self, struct Shader *const *value);

void Load__Q218Shader_SAC_LitProp28AglShaderProfile_SAC_LitProp(struct ShaderProfile *self)
{
    struct Shader *shader = __Q218Shader_SAC_LitProp21AglShader_SAC_LitPropPCcT1(
        _Alloc__6ApeMemUi10ApeMemPooli(0xC, 0, 16), 0, 0);

    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &shader);
}
