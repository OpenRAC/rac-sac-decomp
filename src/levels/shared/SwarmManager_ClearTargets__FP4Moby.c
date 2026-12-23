/* SwarmManager_ClearTargets__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the target word of the seven swarm slots to -1.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_1B6A00.c.
 */

void SwarmManager_ClearTargets__FP4Moby(char *object)
{
    char *place = *(char **)(object + 0x58) + 4;
    unsigned int index = 0;
    do {
        *(int *)place = -1;
        ++index;
        place += 0x14;
    } while (index < 7);
}
