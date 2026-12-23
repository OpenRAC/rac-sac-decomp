/* ENEMYTARGET_SetTargetMoby__FUiP4Moby -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the target object of one enemy target record.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/18_multiplayer_03/LEVEL_18_1156F8.c.
 */

struct Item
{
    char pad[0x5C];
    int field;
    char tail[4];
};

extern struct Item D_L01_0031AB40[];

void ENEMYTARGET_SetTargetMoby__FUiP4Moby(int index, int value)
{
    D_L01_0031AB40[index].field = value;
}
