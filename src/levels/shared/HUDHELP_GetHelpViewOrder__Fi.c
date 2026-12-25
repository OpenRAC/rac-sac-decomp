/* HUDHELP_GetHelpViewOrder__Fi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the position at which a help message was viewed.
 */

typedef struct {
    unsigned short viewOrder : 14;
    unsigned short forgotten : 1;
    unsigned short unk_15 : 1;
} HelpRecord;

typedef struct {
    char pad_000[0x900];
    HelpRecord help[0x2F0]; /* 0x900, help ids are negative */
} GlobalVars;

extern GlobalVars *pGV;

int HUDHELP_GetHelpViewOrder__Fi(int id)
{
    HelpRecord *help = pGV->help;

    return help[-id].viewOrder;
}
