/* Construct the shader base and install its virtual table. */

struct AglShaderBase {
    unsigned char prefix[8];
    const void *vtable;
};

extern unsigned char D_FE_10F9F8[];
extern struct AglShaderBase *__13AglShaderBase(struct AglShaderBase *self);

struct AglShaderBase *__Q218Shader_SprParticle21AglShader_SprParticlePCc(
    struct AglShaderBase *self, const char *name)
{
    __13AglShaderBase(self);
    self->vtable = D_FE_10F9F8;
    return self;
}
