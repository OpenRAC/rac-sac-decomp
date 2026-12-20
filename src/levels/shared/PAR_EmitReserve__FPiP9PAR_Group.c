/* PAR_EmitReserve__FPiP9PAR_Group -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the group's reserve entry, selected by its 16-bit count at +0x10
 * (entries are 0x2C bytes apart), to the emit helper.
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_1647E8.c.
 */

typedef struct PARGroup {
    char pad_00[0x10];
    unsigned short count;       /* 0x10 */
} PARGroup;

extern char D_L01_0032240C[];
extern void func_L01_060158(int *out, PARGroup *group, char *entry);

void PAR_EmitReserve__FPiP9PAR_Group(int *out, PARGroup *group)
{
    func_L01_060158(out, group, D_L01_0032240C + group->count * 0x2C);
}
