/* HUDHELP_PretendHelpWasShown__Fi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks a help message as shown unless it already was.
 */

typedef struct GlobalVars {
    char pad_000[0x900];
    unsigned short helpFlags[1]; /* 0x900, indexed by negative help ids */
} GlobalVars;

extern GlobalVars *pGV;

extern int HUDHELP_WasShown__Fi(int id);

int HUDHELP_PretendHelpWasShown__Fi(int id)
{
    if (HUDHELP_WasShown__Fi(id)) {
        return 0;
    }
    pGV->helpFlags[-id] |= 0x8000;
    return 1;
}
