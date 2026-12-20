/* SludgeArmor_SpawnFootprint__FP7MATRIX4PC15CollSurfaceInfofb -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a sludge armor footprint decal on the given surface, using the
 * level's footprint ramp and circle volume settings. The float argument is
 * not used; the call passes 0.0f.
 */

extern int D_L03_0029751C;
extern char D_L03_00297598[];
extern char D_L03_002975B8[];
extern void Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
    int kind, void *matrix, void *surface, void *ramp, void *circle, int flag, float scale);

void SludgeArmor_SpawnFootprint__FP7MATRIX4PC15CollSurfaceInfofb(void *matrix, void *surface, float unused, int flag)
{
    Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
        D_L03_0029751C, matrix, surface, D_L03_00297598, D_L03_002975B8, flag, 0.0f);
}
