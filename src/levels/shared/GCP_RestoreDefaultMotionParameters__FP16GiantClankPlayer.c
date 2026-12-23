/* GCP_RestoreDefaultMotionParameters__FP16GiantClankPlayer -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the seven motion parameters of the giant player.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/10_quodrona/LEVEL_10_174130.c.
 */

void GCP_RestoreDefaultMotionParameters__FP16GiantClankPlayer(char *object)
{
    *(int *)(object + 0xB70) = 0;
    *(int *)(object + 0xB74) = 0;
    *(int *)(object + 0xB80) = 0;
    *(int *)(object + 0xB78) = 0;
    *(int *)(object + 0xB7C) = 0;
    *(int *)(object + 0xB84) = 0;
    *(int *)(object + 0xB88) = 0;
}
