/* Replace the primitive-type field in the material flags. */

unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(
    unsigned int flags, unsigned int primitive)
{
    return (flags & 0xFFF3FFFFU) | ((primitive & 3U) << 18);
}
