/* BOLTACTOR_Reset__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the bolt actor's two flags, resets its grid and its ball-physics
 * dispatcher.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_154BA8.c.
 */

extern char g_boltActor[];
extern void BOLTACTOR_GridReset__Fv(void);
extern void BALLPHYSICS_DispatcherReset__FP22BALLPHYSICS_Dispatcher(void *dispatcher);

void BOLTACTOR_Reset__Fv(void)
{
    char *bolt = g_boltActor;

    bolt[0x289] = 0;
    bolt[0x2A4] = 0;
    BOLTACTOR_GridReset__Fv();
    BALLPHYSICS_DispatcherReset__FP22BALLPHYSICS_Dispatcher(bolt + 0x54);
}
