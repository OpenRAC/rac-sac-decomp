/* GCS_GetAsteroidRewardIndex__Fi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the first reward index of the level state to the given number.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0F7178.c.
 */

struct Holder
{
    char pad[0x441A0];
    int field;
};

extern struct Holder g_gcs;

int GCS_GetAsteroidRewardIndex__Fi(int value)
{
    return g_gcs.field + value;
}
