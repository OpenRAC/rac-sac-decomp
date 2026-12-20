/* Load__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarp -- 156 bytes. FE.REL 0x0EE540 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * redundant alias or copy: Two blocks `{ void *item = first;
 * Append(&self->shaders, &item); }` and the same for `second`..
 *
 * Creates the two screen-warp shader objects and appends each one to the
 * shader profile's shader list.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

struct AglShaderProfile_ScreenWarp {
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
extern char _vt$Q217Shader_ScreenWarp20AglShader_ScreenWarp[];

void Load__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarp(struct AglShaderProfile_ScreenWarp *self)
{
    void *first;
    void *second;

    first = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);
    __13AglShaderBase(first);
    ((struct AglShaderObj *)first)->vtbl = _vt$Q217Shader_ScreenWarp20AglShader_ScreenWarp;
    {
        void *item = first;

        Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &item);
    }

    second = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);
    __13AglShaderBase(second);
    ((struct AglShaderObj *)second)->vtbl = _vt$Q217Shader_ScreenWarp20AglShader_ScreenWarp;
    {
        void *item = second;

        Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders, &item);
    }
}
