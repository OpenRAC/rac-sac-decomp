/* FIRSTPERSON_GetMaxControlVel__Fv -- 20 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_06AE48.c.
 */

float FIRSTPERSON_GetMaxControlVel__Fv(void *object)
{
    return 90.0f * (3.14159265f / 180.0f) * (1.0f / 25.0f);
}
