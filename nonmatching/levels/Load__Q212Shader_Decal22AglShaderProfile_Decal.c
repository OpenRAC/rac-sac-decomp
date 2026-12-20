/* Load__Q212Shader_Decal22AglShaderProfile_Decal -- 156 bytes. FE.REL 0x0EF970 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * redundant alias or copy: Two blocks `{ void *item = first;
 * Append(&self->shaders, &item); }` and the same for `second`. The copy is
 * a redundant alias; the Debug and Water sources pass the address of the
 * pointer directly..
 *
 * Creates the two decal shader objects and appends each one to the shader
 * profile's shader list.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

struct AglShaderProfile_Decal {
    char pad_00[8];
    struct ApeArray shaders;                       /* 0x08 */
};

struct AglShaderObj {
    char pad_00[8];
    void *vtbl;                                    /* 0x08 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *__13AglShaderBase(void *self);
extern int Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(struct ApeArray *self, void *const *value);
extern char _vt$Q212Shader_Decal15AglShader_Decal[];

void Load__Q212Shader_Decal22AglShaderProfile_Decal(struct AglShaderProfile_Decal *self)
{
    void *first;
    void *second;

    first = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);
    __13AglShaderBase(first);
    ((struct AglShaderObj *)first)->vtbl = _vt$Q212Shader_Decal15AglShader_Decal;
    {
        void *item = first;

        Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &item);
    }

    second = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);
    __13AglShaderBase(second);
    ((struct AglShaderObj *)second)->vtbl = _vt$Q212Shader_Decal15AglShader_Decal;
    {
        void *item = second;

        Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &item);
    }
}
