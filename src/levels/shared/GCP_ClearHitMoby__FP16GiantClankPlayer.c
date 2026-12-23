/* GCP_ClearHitMoby__FP16GiantClankPlayer -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the list of sixteen objects that were hit and its count.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/10_quodrona/LEVEL_10_173898.c.
 */

void GCP_ClearHitMoby__FP16GiantClankPlayer(char *object)
{
    char *child = *(char **)(*(char **)(object + 0x260) + 0x58);
    int *word = (int *)(child + 0xD18);
    int count;
    for (count = 15; count >= 0; count--)
        *word-- = 0;
    *(int *)(child + 0xD1C) = 0;
}
