/* GAMELOCDBASE_GetCityName__FUi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the city name string for a location index; indices outside the
 * table, and lookups that produce the undefined-string marker, fall back to
 * the default entry.
 *
 * Adapted from rac5-sm-decomp src/levels/frontend/FRONTEND_01FE90.c.
 */

extern int D_FE_00108948[];
extern char *D_FE_001088C0;
extern char g_UndefString[];
extern char *GetStr__Fi(int index);

char *GAMELOCDBASE_GetCityName__FUi(unsigned int index)
{
    char *name;

    if (index == 0)
        return D_FE_001088C0;
    if (index >= 0x20)
        return D_FE_001088C0;
    name = GetStr__Fi(D_FE_00108948[index]);
    if (name != g_UndefString)
        return name;
    return D_FE_001088C0;
}
