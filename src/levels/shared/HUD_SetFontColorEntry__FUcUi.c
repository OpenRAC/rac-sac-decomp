/* HUD_SetFontColorEntry__FUcUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets one of the eight font palette colours. Returns whether the index was
 * valid.
 */

extern unsigned int HUD_gFontColorEntry[];

int HUD_SetFontColorEntry__FUcUi(unsigned char index, unsigned int color)
{
    int valid = 0;

    if (index < 8) {
        HUD_gFontColorEntry[index] = color;
        valid = 1;
    }
    return valid;
}
