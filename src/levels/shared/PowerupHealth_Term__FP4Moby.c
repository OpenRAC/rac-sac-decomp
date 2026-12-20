/* PowerupHealth_Term__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the powerup's particles, then notifies the crate-health child
 * record when its first field is set.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_19C938.c.
 */

extern void PowerupHealth_DestroyAllParticles__FP4Moby(char *moby);
extern void CrateHealth_PowerupStolen__FP4MobyT0(char *child, char *moby);

void PowerupHealth_Term__FP4Moby(char *moby)
{
    char *rec;
    char *child;

    PowerupHealth_DestroyAllParticles__FP4Moby(moby);
    rec = *(char **)(moby + 0x54);
    child = *(char **)(rec + 0x30);
    if (child != 0) {
        CrateHealth_PowerupStolen__FP4MobyT0(child, moby);
    }
}
