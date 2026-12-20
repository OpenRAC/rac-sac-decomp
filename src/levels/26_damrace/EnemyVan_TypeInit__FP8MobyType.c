/* EnemyVan_TypeInit__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the van vehicle config, registers the firecracker entry for
 * built-in id 3, and stores the moby type pointer passed in.
 *
 * Adapted from rac-sac-decomp src/levels/30_boss/KlunkGadetbot_InitType__FP8MobyType.c.
 */

struct MobyType;

extern void Vehicle_ConfigRefresh__FP13VehicleConfig(void *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned char D_L26_00203B90[];
extern struct MobyType *D_L26_00203B8C;

void EnemyVan_TypeInit__FP8MobyType(struct MobyType *type)
{
    Vehicle_ConfigRefresh__FP13VehicleConfig(D_L26_00203B90);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(3);
    D_L26_00203B8C = type;
}
