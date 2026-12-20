/* GAMEMAP_FindColorIndexFromRevealMap__FUi -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks a color up in the palette of the reveal-map texture and returns its
 * index, -1 when absent or without a palette, 0 when there is no texture.
 */

struct AglTexture;

typedef struct tGAMEMAP_Memory {
    char pad_00000[0x40324];
    unsigned int revealMapTexture;  /* 0x40324 */
} tGAMEMAP_Memory;

extern tGAMEMAP_Memory GAMEMAP_g_Memory;

extern struct AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int id);
extern unsigned int *GetPalettePtr__10AglTexture(struct AglTexture *self);

int GAMEMAP_FindColorIndexFromRevealMap__FUi(unsigned int color)
{
    tGAMEMAP_Memory *mem = &GAMEMAP_g_Memory;
    unsigned int *palette;
    unsigned int i;

    if (mem->revealMapTexture == 0) {
        return 0;
    }
    if (GetTextureID__14DrawObjManagerUi(mem->revealMapTexture) == 0) {
        return 0;
    }
    palette = GetPalettePtr__10AglTexture(
        GetTextureID__14DrawObjManagerUi(mem->revealMapTexture));
    if (palette == 0) {
        return -1;
    }
    for (i = 0; i < 0x100; i++) {
        if (palette[i] == color) {
            return i;
        }
    }
    return -1;
}
