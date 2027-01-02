/* GAMELOCDBASE_GetPlanetName__FUi -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Returns the display name for a planet id. Ids 1 to 30 index a name table
 * whose entries are string keys; id 31 has its own key; ids outside that
 * range, and table entries that resolve to the undefined-string placeholder,
 * fall back to the default name pointer.
 */

extern char *GetStr__Fi(int key);
extern int D_FE_001088C8[];
extern char *D_FE_001088C0;
extern char g_UndefString[];

char *GAMELOCDBASE_GetPlanetName__FUi(unsigned int planet)
{
    char *name;

    if (planet == 0) {
        return D_FE_001088C0;
    }
    if (planet < 0x20) {
        if (planet == 0x1F) {
            return GetStr__Fi(0x21E);
        }
        name = GetStr__Fi(D_FE_001088C8[planet]);
        if (name != g_UndefString) {
            return name;
        }
    }
    return D_FE_001088C0;
}
