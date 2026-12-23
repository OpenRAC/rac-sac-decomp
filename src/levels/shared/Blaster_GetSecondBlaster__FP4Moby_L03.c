/* Blaster_GetSecondBlaster__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the second blaster of an object of the blaster class, otherwise 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_16_12BBD8.c.
 */

int Blaster_GetSecondBlaster__FP4Moby(char *object)
{
    char *child = *(char **)(object + 0x40);
    if (*(unsigned int *)(child + 0x30) != 0xE997AD78u)
        return 0;
    return *(int *)(*(char **)(object + 0x58) + 0xC);
}
