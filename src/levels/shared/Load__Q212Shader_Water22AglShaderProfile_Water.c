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
extern struct Shader *__Q212Shader_Water15AglShader_WaterPCcT1(
    struct Shader *self, const char *name, const char *variant);
extern int Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(
    struct ShaderArray *self, struct Shader *const *value);

void Load__Q212Shader_Water22AglShaderProfile_Water(struct ShaderProfile *self)
{
    struct Shader *shader = __Q212Shader_Water15AglShader_WaterPCcT1(
        _Alloc__6ApeMemUi10ApeMemPooli(0xC, 0, 16), 0, 0);

    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &shader);
}
