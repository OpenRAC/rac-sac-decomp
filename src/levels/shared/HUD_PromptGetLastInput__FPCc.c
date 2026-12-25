/* HUD_PromptGetLastInput__FPCc -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the last input of the active prompt when it shows the given text,
 * and 0 otherwise.
 */

extern int D_L01_0025CC00;
extern const char *D_L01_0025CC08;
extern int D_L01_0025CC0C;

int HUD_PromptGetLastInput__FPCc(const char *text)
{
    if (D_L01_0025CC00 != 1 || D_L01_0025CC08 != text) {
        return 0;
    }
    return D_L01_0025CC0C;
}
