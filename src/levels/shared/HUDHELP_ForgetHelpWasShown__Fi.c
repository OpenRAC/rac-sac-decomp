/* HUDHELP_ForgetHelpWasShown__Fi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks a help message that was shown as forgotten.
 */

typedef struct GlobalVars {
    char pad_000[0x900];
    unsigned short helpFlags[1]; /* 0x900, indexed by negative help ids */
} GlobalVars;

extern GlobalVars *pGV;

extern int HUDHELP_WasShown__Fi(int id);

int HUDHELP_ForgetHelpWasShown__Fi(int id)
{
    if (!HUDHELP_WasShown__Fi(id)) {
        return 0;
    }
    pGV->helpFlags[-id] |= 0x4000;
    return 1;
}
