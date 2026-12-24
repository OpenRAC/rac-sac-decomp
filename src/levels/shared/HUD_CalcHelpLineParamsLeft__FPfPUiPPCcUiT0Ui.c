/* HUD_CalcHelpLineParamsLeft__FPfPUiPPCcUiT0Ui -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the first text scale at which all the strings of a help line fit in the
 * width, then spreads them from the left edge with equal gaps. Returns 0 when no
 * scale fits or there is a single string.
 */

extern float *HUD_DefaultTextScales__Fv(void);
extern unsigned int HUD_CalcReqPixelWidth__FPPCcUi(const char **texts, unsigned int count);
extern int HUD_FontStringPixelLength__FPCc(const char *text);

int HUD_CalcHelpLineParamsLeft__FPfPUiPPCcUiT0Ui(float *scale, unsigned int *xs, const char **texts,
                                                 unsigned int width, float *scales, unsigned int left)
{
    unsigned int count = 0;
    unsigned int total;
    unsigned int space;
    unsigned int gap;
    unsigned int best;
    unsigned int i;

    while (texts[count] != 0) {
        count++;
    }
    if (scales == 0) {
        scales = HUD_DefaultTextScales__Fv();
    }
    total = HUD_CalcReqPixelWidth__FPPCcUi(texts, count);

    for (best = 0; scales[best] > 0.001f; best++) {
        if ((float)total * scales[best] <= (float)width) {
            *scale = scales[best];
            break;
        }
    }
    if (scales[best] < 0.001f) {
        return 0;
    }

    space = width - (unsigned int)((float)total * scales[best]);
    if (count == 1) {
        return 0;
    }
    gap = space / (count - 1);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            xs[i] = xs[i - 1] + gap + (unsigned int)(scales[best] * (float)HUD_FontStringPixelLength__FPCc(texts[i - 1]));
        } else {
            xs[0] = left;
        }
    }
    return 1;
}
