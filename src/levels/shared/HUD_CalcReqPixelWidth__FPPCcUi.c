/* HUD_CalcReqPixelWidth__FPPCcUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds up the pixel widths of a list of strings in the current font.
 */

extern int HUD_FontStringPixelLength__FPCc(const char *text);

int HUD_CalcReqPixelWidth__FPPCcUi(const char **strings, unsigned int count)
{
    int width = 0;
    unsigned int i;

    for (i = 0; i < count; i++)
        width += HUD_FontStringPixelLength__FPCc(strings[i]);
    return width;
}
