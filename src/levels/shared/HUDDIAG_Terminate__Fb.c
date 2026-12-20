/* HUDDIAG_Terminate__Fb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts down the diagnostic HUD: clears its state words and, when it was
 * active and the shutdown is not silent, plays the closing HUD sound.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HUDPROMQ_Terminate__Fb.c.
 */

extern int D_FE_000FB728;
extern int D_FE_000FB718;
extern int D_FE_000FB738;
extern int D_FE_000FB734;

extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

void HUDDIAG_Terminate__Fb(int silent)
{
    int active;

    active = D_FE_000FB728;
    D_FE_000FB738 = 0;
    D_FE_000FB718 = 0;
    if (active != 0) {
        if (!silent) {
            HUDSOUND_Play__F9eHUDSOUND(7);
        }
    }
    D_FE_000FB728 = 0;
    D_FE_000FB734 = 0;
}
