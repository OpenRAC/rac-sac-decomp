/* HUDPROMQ_Terminate__Fb -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts down the prompt queue: clears its state words and, when a prompt was
 * active and the shutdown is not silent, plays the closing HUD sound.
 */

extern int D_FE_000FC82C;
extern int D_FE_000FC838;
extern int D_FE_000FC820;

extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

void HUDPROMQ_Terminate__Fb(int silent)
{
    D_FE_000FC82C = 0;
    if (D_FE_000FC838 != 0 && !silent) {
        HUDSOUND_Play__F9eHUDSOUND(7);
    }
    D_FE_000FC838 = 0;
    D_FE_000FC820 = 0;
}
