/* Replace the vertex-format field in the material flags. */

unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(
    unsigned int flags, unsigned int format)
{
    return (flags & 0xFFFC3FFFU) | ((format & 0xFU) << 14);
}
