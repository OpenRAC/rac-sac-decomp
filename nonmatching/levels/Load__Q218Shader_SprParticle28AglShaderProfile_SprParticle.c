/* Load__Q218Shader_SprParticle28AglShaderProfile_SprParticle -- 156 bytes. FE.REL 0x0EFD20 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * redundant alias or copy: Two blocks `{ void *item = first;
 * Append(&self->shaders, &item); }` and the same for `second`..
 *
 * Creates the two sprite particle shader objects and appends each one to
 * the shader profile's shader list.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

struct AglShaderProfile_SprParticle {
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
extern char _vt$Q218Shader_SprParticle21AglShader_SprParticle[];

void Load__Q218Shader_SprParticle28AglShaderProfile_SprParticle(struct AglShaderProfile_SprParticle *self)
{
    void *first;
    void *second;

    first = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);
    __13AglShaderBase(first);
    ((struct AglShaderObj *)first)->vtbl = _vt$Q218Shader_SprParticle21AglShader_SprParticle;
    {
        void *item = first;

        Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &item);
    }

    second = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);
    __13AglShaderBase(second);
    ((struct AglShaderObj *)second)->vtbl = _vt$Q218Shader_SprParticle21AglShader_SprParticle;
    {
        void *item = second;

        Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &item);
    }
}
