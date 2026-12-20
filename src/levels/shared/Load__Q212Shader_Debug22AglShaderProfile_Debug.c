/* Load__Q212Shader_Debug22AglShaderProfile_Debug -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two debug shaders of a shader profile and appends them to the
 * profile's shader array.
 */

struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

struct ShaderProfile {
    unsigned char pad_00[8];     /* 0x00 */
    struct ApeArray shaders;     /* 0x08 */
};

extern char D_FE_00136810[];
extern char D_FE_00136818[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *__Q212Shader_Debug15AglShader_DebugPCcT1(void *self, const char *name, const char *variant);
extern int Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(struct ApeArray *self, void *const *value);

void Load__Q212Shader_Debug22AglShaderProfile_Debug(struct ShaderProfile *self)
{
    void *first;
    void *second;

    first = __Q212Shader_Debug15AglShader_DebugPCcT1(_Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16),
                                                     D_FE_00136810, D_FE_00136810);
    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &first);
    second = __Q212Shader_Debug15AglShader_DebugPCcT1(_Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16),
                                                      D_FE_00136818, D_FE_00136810);
    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &second);
}
