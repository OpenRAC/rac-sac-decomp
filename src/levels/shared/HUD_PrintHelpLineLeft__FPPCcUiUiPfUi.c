/* HUD_PrintHelpLineLeft__FPPCcUiUiPfUi -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lays out a left-aligned help line for a NULL-terminated list of strings and
 * prints it. The layout routine computes the horizontal positions and the
 * scale; the entry count is the number of strings before the terminating NULL.
 */

extern int HUD_CalcHelpLineParamsLeft__FPfPUiPPCcUiT0Ui(float *scale, unsigned int *xs, const char **texts, unsigned int x, float *out, unsigned int flags);
extern void HUD_PrintHelpLine__FUiPPCcPUiUiff(unsigned int count, const char **texts, unsigned int *xs, unsigned int y, float sx, float sy);

int HUD_PrintHelpLineLeft__FPPCcUiUiPfUi(const char **texts, unsigned int y, unsigned int x, float *out, unsigned int flags)
{
    unsigned int xs[12];
    float scale;
    unsigned int count;

    if (HUD_CalcHelpLineParamsLeft__FPfPUiPPCcUiT0Ui(&scale, xs, texts, x, out, flags) != 0) {
        count = 0;
        while (texts[count] != 0)
            count++;
        HUD_PrintHelpLine__FUiPPCcPUiUiff(count, texts, xs, y, scale, scale);
        return 1;
    }
    return 0;
}
