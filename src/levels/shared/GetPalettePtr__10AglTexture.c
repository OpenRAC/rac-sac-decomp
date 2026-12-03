/* Return the palette address from the embedded texture. */

struct AgxTexture;
struct AglTexture;

extern unsigned int GetPalette__10AgxTexture(struct AgxTexture *texture);

unsigned int GetPalettePtr__10AglTexture(struct AglTexture *texture)
{
    return GetPalette__10AgxTexture((struct AgxTexture *)((unsigned char *)texture + 0x38));
}
