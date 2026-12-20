/* Arena2Trash_TypeInit__FP8MobyType -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the ball-physics dispatcher of the trash object and refreshes
 * two of its configuration tables.
 *
 * Adapted from rac-sac-decomp src/levels/shared/LWSHRAPNEL_Init__Fv.c.
 */

extern char g_Arena2Trash_physics[];
extern char D_L09_00292BF8[];
extern char D_L09_00292C50[];

extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(void *t,
    unsigned short *value, unsigned int first, int other, unsigned int second, int extra);
extern void BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(void *cfg);

void Arena2Trash_TypeInit__FP8MobyType(void *moby)
{
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(g_Arena2Trash_physics,
        (unsigned short *)(g_Arena2Trash_physics + 0x2C), 0x10, 2, 4, 8);
    BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(D_L09_00292BF8);
    BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(D_L09_00292C50);
}
