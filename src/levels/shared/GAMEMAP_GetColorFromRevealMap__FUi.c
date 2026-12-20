/* GAMEMAP_GetColorFromRevealMap__FUi -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a palette entry of the reveal-map texture; -1 when there is no
 * texture handle or palette, 0 when the handle resolves to no texture.
 */

struct AglTexture;

struct GamemapMemory {
    char pad_00000[0x40324];
    unsigned int revealTexture;     /* 0x40324 */
};

extern struct GamemapMemory GAMEMAP_g_Memory;
extern struct AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int handle);
extern int *GetPalettePtr__10AglTexture(struct AglTexture *texture);

int GAMEMAP_GetColorFromRevealMap__FUi(unsigned int index)
{
    int *palette;

    if (GAMEMAP_g_Memory.revealTexture == 0)
        return -1;
    if (GetTextureID__14DrawObjManagerUi(GAMEMAP_g_Memory.revealTexture) == 0)
        return 0;
    palette = GetPalettePtr__10AglTexture(
        GetTextureID__14DrawObjManagerUi(GAMEMAP_g_Memory.revealTexture));
    if (palette == 0)
        return -1;
    return palette[index];
}
