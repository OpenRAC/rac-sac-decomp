/* SkyscrapersHelpManager_ShouldPlayNinjaDissapear__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the help text about the disappearing ninjas is still to be shown.
 */

extern int HUDHELP_WasShown__Fi(int id);

unsigned char SkyscrapersHelpManager_ShouldPlayNinjaDissapear__Fv(void)
{
    return HUDHELP_WasShown__Fi(-0x159) ^ 1;
}
