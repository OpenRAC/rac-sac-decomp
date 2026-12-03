/* Forward the operation to the existing handler. */

extern void aglPs2RenderSetState__FP13sceVif1PacketR14AglRenderStateP10AglTextureT2(unsigned long long, int, int, int);

void aglPs2RenderSetMaterialState__FP13sceVif1PacketP11AglMaterial(unsigned long long argument1, int argument2)
{
    aglPs2RenderSetState__FP13sceVif1PacketR14AglRenderStateP10AglTextureT2 (argument1, argument2 + 0x58, *(int *)(argument2 + 0x14), (long)*(int *)(argument2 + 0x18));
}
