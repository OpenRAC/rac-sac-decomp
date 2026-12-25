/* FirePlace_GetInitialScale__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the scale the fireplace had when the level was loaded.
 */

typedef struct Moby Moby;

typedef struct FirePlacePvars {
    float scale; /* 0x00 */
} FirePlacePvars;

extern const FirePlacePvars *LEVEL_GetBackupMobyPvars__FP4Moby(Moby *moby);

float FirePlace_GetInitialScale__FP4Moby(Moby *moby)
{
    return LEVEL_GetBackupMobyPvars__FP4Moby(moby)->scale;
}
