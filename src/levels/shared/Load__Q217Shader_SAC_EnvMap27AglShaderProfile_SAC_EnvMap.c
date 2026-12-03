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
extern struct Shader *__Q217Shader_SAC_EnvMap20AglShader_SAC_EnvMapPCcT1(
    struct Shader *self, const char *name, const char *variant);
extern int Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(
    struct ShaderArray *self, struct Shader *const *value);

void Load__Q217Shader_SAC_EnvMap27AglShaderProfile_SAC_EnvMap(struct ShaderProfile *self)
{
    struct Shader *shader = __Q217Shader_SAC_EnvMap20AglShader_SAC_EnvMapPCcT1(
        _Alloc__6ApeMemUi10ApeMemPooli(0xC, 0, 16), 0, 0);

    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &shader);
}
