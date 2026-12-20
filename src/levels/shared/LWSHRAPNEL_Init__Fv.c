/* LWSHRAPNEL_Init__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the ball-physics dispatcher of the shrapnel object, using the
 * table that starts 0x2C bytes into it.
 */

extern char g_lwshrapnel[];
extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(void *t,
    unsigned short *value, unsigned int first, int other, unsigned int second, int extra);

void LWSHRAPNEL_Init__Fv(void)
{
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(g_lwshrapnel,
        (unsigned short *)(g_lwshrapnel + 0x2C), 0x200, 2, 4, 8);
}
