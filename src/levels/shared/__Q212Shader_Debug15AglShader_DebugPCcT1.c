/* __Q212Shader_Debug15AglShader_DebugPCcT1 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the shader base, installs the debug shader's virtual table
 * and loads the named shader program with the given variant.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__Q216Shader_Primitive14AglShader_PrimPCc.c.
 */

struct AglShaderParamDef;

struct AglShader_Debug {
    char pad_00[8];
    const void *vtable; /* 0x08 */
};

extern unsigned char _vt$Q212Shader_Debug15AglShader_Debug[];
extern struct AglShader_Debug *__13AglShaderBase(struct AglShader_Debug *self);
extern void Load__9AglShaderPCcT1PC17AglShaderParamDef(struct AglShader_Debug *self,
    const char *name, const char *variant, const struct AglShaderParamDef *params);

struct AglShader_Debug *__Q212Shader_Debug15AglShader_DebugPCcT1(
    struct AglShader_Debug *self, const char *name, const char *variant)
{
    __13AglShaderBase(self);
    self->vtable = _vt$Q212Shader_Debug15AglShader_Debug;
    Load__9AglShaderPCcT1PC17AglShaderParamDef(self, name, variant, 0);
    return self;
}
