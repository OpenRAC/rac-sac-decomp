/* HUD_CalcHelpLineParamsLeft__FPfPUiPCUiUiT0Ui -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the strings of a zero-terminated list of text ids and lays them out
 * as one left-aligned help line.
 */

extern char *GetStr__Fi(int id);
extern int HUD_CalcHelpLineParamsLeft__FPfPUiPPCcUiT0Ui(float *scale, unsigned int *xs, const char **texts,
                                                        unsigned int width, float *scales, unsigned int left);

int HUD_CalcHelpLineParamsLeft__FPfPUiPCUiUiT0Ui(float *scale, unsigned int *xs, const unsigned int *ids,
                                                 unsigned int width, float *scales, unsigned int left)
{
    const char *texts[12];
    unsigned int count = 0;
    unsigned int i;

    while (ids[count] != 0) {
        count++;
    }
    for (i = 0; i < count; i++) {
        texts[i] = GetStr__Fi(ids[i]);
    }
    texts[count] = 0;
    return HUD_CalcHelpLineParamsLeft__FPfPUiPPCcUiT0Ui(scale, xs, texts, width, scales, left);
}
