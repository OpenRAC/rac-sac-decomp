/* NinjaSmokeSpiral_CreateGroup__FP21NinjaSmokeSpiralGroupPC22NinjaSmokeSpiralConfigiP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the particle group, then stores the config pointer and the
 * Moby pointer into the group record.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_126998.c.
 */

struct NinjaSmokeSpiralGroup {
    char pad00[0x14];
    void *moby;         /* 0x14 */
    void *config;       /* 0x18 */
};

extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int count, int mode);

void NinjaSmokeSpiral_CreateGroup__FP21NinjaSmokeSpiralGroupPC22NinjaSmokeSpiralConfigiP4Moby(
    struct NinjaSmokeSpiralGroup *self, void *config, int count, void *moby)
{
    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(self, count, 0);
    self->moby = moby;
    self->config = config;
}
