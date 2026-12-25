/* LEVEL_IsGroupOverridedOn__FUc -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the group's bit is set in the mask of groups forced on.
 */

extern unsigned long long D_L01_0024D440;

int LEVEL_IsGroupOverridedOn__FUc(unsigned char group)
{
    return (D_L01_0024D440 & (1LL << group)) != 0;
}
