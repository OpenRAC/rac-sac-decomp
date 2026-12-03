/* Adapted from the measured sibling routine _$_Q212Shader_Debug22AglShaderProfile_Debug. */

/* Destroy the embedded array and release a deleting shader profile. */

struct ApeArrayBase;

struct ShaderProfile {
    unsigned char beforeArray[8];
    unsigned char array[0x14];
    const void *vtable;
};

extern unsigned char D_FE_10FFC8[];
extern void Destroy__12ApeArrayBase(struct ApeArrayBase *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_16AglShaderProfile(
    struct ShaderProfile *self, int flags)
{
    self->vtable = D_FE_10FFC8;
    Destroy__12ApeArrayBase((struct ApeArrayBase *)self->array);
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
