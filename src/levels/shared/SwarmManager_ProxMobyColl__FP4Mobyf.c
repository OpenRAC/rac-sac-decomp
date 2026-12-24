/* SwarmManager_ProxMobyColl__FP4Mobyf -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of mobys that a sphere around the record finds.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1649F0.c.
 */

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(void *, int, void *, float, int, int, int, int);

int SwarmManager_ProxMobyColl__FP4Mobyf(char *record, float radius)
{
    char scratch[128];
    return MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(scratch, 0x20, record + 0x30, radius, 0x129, 0x101, 2, 1);
}
