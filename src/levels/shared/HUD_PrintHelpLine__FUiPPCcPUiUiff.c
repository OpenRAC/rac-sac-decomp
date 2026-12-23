/* HUD_PrintHelpLine__FUiPPCcPUiUiff -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a row of help strings, one scaled left-aligned font call per entry.
 * Each entry has its own horizontal position; the vertical position and both
 * scale factors are shared by the whole row.
 */

extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float sx, float sy);

void HUD_PrintHelpLine__FUiPPCcPUiUiff(unsigned int count, const char **texts, unsigned int *xs, unsigned int y, float sx, float sy)
{
    unsigned int i;

    for (i = 0; i < count; i++)
        HUD_FontPrintLeftScaled__FssPCcff(xs[i], y, texts[i], sx, sy);
}
