/* Lvl03DanceController_StopAnimeWoosh__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the anime woosh effect and moves the dance controller's state byte
 * from 1 to 2; does nothing when the state is not 1.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/HighStakesGB_EntryCamOnce__FP7MATRIX4f.c.
 */

extern unsigned char *D_L07_0025BFC0;
extern void AnimeWoosh_Stop__Fb(int stop);

void Lvl03DanceController_StopAnimeWoosh__Fv(void)
{
    unsigned char *sub;

    sub = *(unsigned char **)(D_L07_0025BFC0 + 0x58);
    if (sub[0x1C0] == 1) {
        AnimeWoosh_Stop__Fb(1);
        sub[0x1C0] = 2;
    }
}
