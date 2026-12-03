/* Construct the shader base and install the specialization's virtual table. */

struct AglShaderBase {
    unsigned char prefix[8];
    const void *vtable;
};

extern unsigned char D_FE_10F9C8[];
extern struct AglShaderBase *__13AglShaderBase(struct AglShaderBase *self);

struct AglShaderBase *__Q213Shader_Shadow16AglShader_ShadowPCcT1(
    struct AglShaderBase *self, const char *name, const char *variant)
{
    __13AglShaderBase(self);
    self->vtable = D_FE_10F9C8;
    return self;
}
