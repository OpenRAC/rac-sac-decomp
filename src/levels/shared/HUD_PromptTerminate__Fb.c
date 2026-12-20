/* HUD_PromptTerminate__Fb -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts down the prompt queue: clears its state words and, when a prompt was
 * active and the shutdown is not silent, plays the closing HUD sound.
 */

extern int D_L01_0025CBF0;
extern int D_L01_0025CC00;
extern int D_L01_003A2F74;

extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

void HUD_PromptTerminate__Fb(int silent)
{
    D_L01_0025CBF0 = 0;
    if (D_L01_0025CC00 != 0 && !silent) {
        HUDSOUND_Play__F9eHUDSOUND(7);
    }
    D_L01_0025CC00 = 0;
    D_L01_003A2F74 = 0;
}
