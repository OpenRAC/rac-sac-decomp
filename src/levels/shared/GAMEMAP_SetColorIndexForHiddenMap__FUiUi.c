/* GAMEMAP_SetColorIndexForHiddenMap__FUiUi -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a colour into one palette entry of the hidden-map texture, if it is loaded.
 */

struct AglTexture;

struct GameMapMemory {
    char pad_00[0x40320];
    unsigned int hiddenMapTexture;      /* 0x40320 */
};

extern struct GameMapMemory GAMEMAP_g_Memory;

extern struct AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int id);
extern unsigned int *GetPalettePtr__10AglTexture(struct AglTexture *texture);

void GAMEMAP_SetColorIndexForHiddenMap__FUiUi(unsigned int index, unsigned int color)
{
    unsigned int *palette;

    if (GAMEMAP_g_Memory.hiddenMapTexture == 0)
        return;
    if (GetTextureID__14DrawObjManagerUi(GAMEMAP_g_Memory.hiddenMapTexture) == 0)
        return;
    palette = GetPalettePtr__10AglTexture(GetTextureID__14DrawObjManagerUi(GAMEMAP_g_Memory.hiddenMapTexture));
    if (palette != 0)
        palette[index] = color;
}
