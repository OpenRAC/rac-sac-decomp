/* __Q216Shader_Primitive14AglShader_PrimPCc -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the shader base, installs the primitive shader's virtual table
 * and loads the named shader program.
 */

struct AglShaderParamDef;

struct AglShader_Prim {
    char pad_00[8];
    const void *vtable; /* 0x08 */
};

extern unsigned char _vt$Q216Shader_Primitive14AglShader_Prim[];
extern struct AglShader_Prim *__13AglShaderBase(struct AglShader_Prim *self);
extern void Load__9AglShaderPCcT1PC17AglShaderParamDef(struct AglShader_Prim *self,
    const char *name, const char *variant, const struct AglShaderParamDef *params);

struct AglShader_Prim *__Q216Shader_Primitive14AglShader_PrimPCc(
    struct AglShader_Prim *self, const char *name)
{
    __13AglShaderBase(self);
    self->vtable = _vt$Q216Shader_Primitive14AglShader_Prim;
    Load__9AglShaderPCcT1PC17AglShaderParamDef(self, name, 0, 0);
    return self;
}
