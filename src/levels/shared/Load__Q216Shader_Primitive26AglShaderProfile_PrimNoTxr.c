/* Load__Q216Shader_Primitive26AglShaderProfile_PrimNoTxr -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a primitive shader, constructs its shader base, installs the
 * primitive shader's virtual table, loads its program and appends it to
 * the profile's shader array.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Load__Q212Shader_Water22AglShaderProfile_Water.c.
 */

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

struct AglShader_Prim {
    unsigned char pad_00[8];
    const void *vtable;       /* 0x08 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void __13AglShaderBase(struct AglShader_Prim *self);
extern unsigned char _vt$Q216Shader_Primitive14AglShader_Prim[];
extern char D_FE_00136830[];
extern void Load__9AglShaderPCcT1PC17AglShaderParamDef(struct AglShader_Prim *self,
    const char *name, const char *variant, const void *params);
extern int Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(
    struct ShaderArray *self, struct Shader *const *value);

void Load__Q216Shader_Primitive26AglShaderProfile_PrimNoTxr(struct ShaderProfile *self)
{
    struct AglShader_Prim *object;
    const char *name;
    struct AglShader_Prim *shader;

    object = _Alloc__6ApeMemUi10ApeMemPooli(0xC, 0, 16);
    name = D_FE_00136830;
    __13AglShaderBase(object);
    object->vtable = _vt$Q216Shader_Primitive14AglShader_Prim;
    Load__9AglShaderPCcT1PC17AglShaderParamDef(object, name, 0, 0);
    shader = object;
    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(&self->shaders,
        (struct Shader *const *)&shader);
}
