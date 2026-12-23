/* HUD_PrintHelpLineLeft__FPCUiUiUiPfUi -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a zero-terminated list of help texts on one line, starting from the
 * left. Returns whether the line could be laid out.
 */

extern char *GetStr__Fi(int id);
extern int HUD_CalcHelpLineParamsLeft__FPfPUiPPCcUiT0Ui(float *scale, unsigned int *xs, const char **texts, unsigned int x, float *out, unsigned int flags);
extern void HUD_PrintHelpLine__FUiPPCcPUiUiff(unsigned int count, const char **texts, unsigned int *xs, unsigned int y, float sx, float sy);

int HUD_PrintHelpLineLeft__FPCUiUiUiPfUi(const unsigned int *ids, unsigned int y, unsigned int x, float *out,
                                         unsigned int flags)
{
    const char *texts[12];
    unsigned int xs[12];
    float scale;
    unsigned int count = 0;
    unsigned int i;
    int printed;

    while (ids[count] != 0) {
        count++;
    }
    for (i = 0; i < count; i++) {
        texts[i] = GetStr__Fi(ids[i]);
    }
    texts[count] = 0;
    if (HUD_CalcHelpLineParamsLeft__FPfPUiPPCcUiT0Ui(&scale, xs, texts, x, out, flags)) {
        HUD_PrintHelpLine__FUiPPCcPUiUiff(count, texts, xs, y, scale, scale);
        printed = 1;
    } else {
        printed = 0;
    }
    return printed;
}
