/* PLAYER_EnableSecondaryAnim__FP6PLAYER -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enables the secondary animation of the right arm unless the state word
 * equals 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0413E8.c.
 */

extern void SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(void *);
void PLAYER_EnableSecondaryAnim__FP6PLAYER(char *record)
{
    if (*(int *)(record + 0x344) != 1)
        SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(record);
}
