/* HUDHELP_ShouldShowOneLiner__Fv -- 64 bytes. LEVEL1.REL 0x0901E8 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x14; 7 of 16 words differ. The compiled body
 * is 60 bytes.
 * Retail keeps the zero result in a saved register across the first call,
 * branches to the epilogue on a nonzero first result, and computes the
 * second call's comparison in a temporary before copying it into the saved
 * register. The attempt compares directly into the saved register and its
 * early branch lands one instruction earlier, so the function is four bytes
 * shorter. Mismatch class is register allocation and control-flow shape.
 *
 * Returns nonzero only when no help is currently showing and no voice-over
 * is playing or queued.
 *
 * Reopen with the second test written as a separate boolean expression
 * returned directly after an early-return on the first test, or with an
 * else branch, to change where the result lives.
 */
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);

int HUDHELP_ShouldShowOneLiner__Fv(void)
{
    int result = 0;

    if (HUDHELP_IsHelpShowing__Fv() == 0) {
        result = (LevelMusic_IsVOPlayingOrQueued__Fv() == 0);
    }
    return result;
}
