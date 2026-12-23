/* VehicleObstacleMineSeeking_Moved__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when the seeking mine was moved from outside: takes over the new position
 * and restores the backup matrix.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct ObstacleVars {
    VEC3 pos;               /* 0x00 */
} ObstacleVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x1C];
    ObstacleVars *vars;      /* 0x58 */
} Moby;

extern void LEVEL_RestoreBackupMobyMatrix__FP4Moby(Moby *moby);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void VehicleObstacleMineSeeking_Moved__FP4Moby(Moby *moby)
{
    Vec3Copy(&moby->vars->pos, &moby->pos);
    LEVEL_RestoreBackupMobyMatrix__FP4Moby(moby);
}
