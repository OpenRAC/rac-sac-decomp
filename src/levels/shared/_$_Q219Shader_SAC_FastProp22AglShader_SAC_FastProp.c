/* Set the resource manager's virtual table and honor the deleting flag. */

struct ResourceManager {
    unsigned char prefix[0x8];
    const void *vtable;
};

extern unsigned char D_FE_10E088[];
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_Q219Shader_SAC_FastProp22AglShader_SAC_FastProp(struct ResourceManager *self,
                                              int flags)
{
    self->vtable = D_FE_10E088;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
