/* GRINDRAIL_GrindLockExit__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves a grind lock: hides all its gates, switches and bombs and clears the
 * flag that says the player is in one.
 */

extern unsigned char g_grindrail_inGrindlock;
extern void GrindrailGate_HideAll__Fv(void);
extern void GrindrailSwitch_HideAll__Fv(void);
extern void GrindrailBomb_HideAll__Fv(void);

void GRINDRAIL_GrindLockExit__Fv(void)
{
    GrindrailGate_HideAll__Fv();
    GrindrailSwitch_HideAll__Fv();
    GrindrailBomb_HideAll__Fv();
    g_grindrail_inGrindlock = 0;
}
