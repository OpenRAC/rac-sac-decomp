/* GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the two timers of a turret to 1e30 so that they never run out.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0FE8B8.c.
 */

void GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(void *a0)
{
    *(float *)((char *)a0 + 0x18) = 1e30f;
    *(float *)((char *)a0 + 0x1C) = 1e30f;
}
