/* Construct the shader base and install its virtual table. */

struct AglShaderBase {
    unsigned char prefix[8];
    const void *vtable;
};

extern unsigned char D_FE_10FBD8[];
extern struct AglShaderBase *__13AglShaderBase(struct AglShaderBase *self);

struct AglShaderBase *__Q217Shader_ScreenWarp20AglShader_ScreenWarpPCc(
    struct AglShaderBase *self, const char *name)
{
    __13AglShaderBase(self);
    self->vtable = D_FE_10FBD8;
    return self;
}
