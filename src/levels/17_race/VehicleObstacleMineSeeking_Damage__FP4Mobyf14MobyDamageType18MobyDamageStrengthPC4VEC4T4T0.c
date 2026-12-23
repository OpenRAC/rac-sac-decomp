/* VehicleObstacleMineSeeking_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the mine up when it is hit. A hit of strength 0 is ignored, and so is
 * any hit while bit 3 of the moby's flags is set.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x64];
    int flags;                      /* 0x64 */
} Moby;

extern void VehicleObstacleMineSeeking_BlowUp__FP4Moby(Moby *moby);

int VehicleObstacleMineSeeking_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *moby, float damage, int type, int strength,
    const VEC4 *position, const VEC4 *direction, Moby *source)
{
    if (strength == 0)
        return 1;
    if (moby->flags & 8)
        return 0;
    VehicleObstacleMineSeeking_BlowUp__FP4Moby(moby);
    return 3;
}
