/* DamPlaneGas_ResetType__FP8MobyType -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern int g_damPlaneGasSound_L27_340FD0;
extern int G_invalidSoundHandle;

void DamPlaneGas_ResetType__FP8MobyType(void *type)
{
    g_damPlaneGasSound_L27_340FD0 = G_invalidSoundHandle;
}
