/* HUD_FitScale__FPcUiPf -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first scale of a zero-terminated list at which the text fits in
 * the given width, or 0 when none does. Without a list the default one is used.
 */

extern int HUD_FontStringPixelLength__FPCc(const char *text);
extern float D_FE_000FB420[];

float HUD_FitScale__FPcUiPf(char *text, unsigned int width, float *scales)
{
    float length = HUD_FontStringPixelLength__FPCc(text);
    int i;

    if (scales == 0)
        scales = D_FE_000FB420;
    for (i = 0; scales[i] > 0.0f; i++) {
        if (scales[i] * length <= width)
            return scales[i];
    }
    return 0.0f;
}
