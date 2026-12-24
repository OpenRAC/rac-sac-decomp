/* GAMELOCDBASE_GetCitPlanName__FUib -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the localized name for a citizen plan index (1..31), chosen from
 * one of two string id tables by the flag argument; index 0 or out of range
 * gives a null result.
 */

extern int D_FE_001089C8[];
extern int D_FE_00108A48[];
extern char *GetStr__Fi(int id);

char *GAMELOCDBASE_GetCitPlanName__FUib(unsigned int index, int flag)
{
    int id;

    if (index == 0) {
        return 0;
    }
    if (index >= 0x20) {
        return 0;
    }
    if (!flag) {
        id = D_FE_001089C8[index];
    } else {
        id = D_FE_00108A48[index];
    }
    return GetStr__Fi(id);
}
