/* HUDHELP_WasShownAndLogged__Fib -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a help message was shown without its logged flag; forgotten
 * messages count only when asked for.
 */

typedef struct GlobalVars {
    char pad_000[0x900];
    unsigned short helpFlags[1]; /* 0x900, indexed by negative help ids */
} GlobalVars;

extern GlobalVars *pGV;

extern int HUDHELP_WasHelpForgotten__Fi(int id);

typedef struct Flag {
    unsigned char value;
} Flag;

int HUDHELP_WasShownAndLogged__Fib(int id, int includeForgotten)
{
    Flag logged;

    logged.value = 0;
    if (pGV->helpFlags[-id] != 0 && (includeForgotten || !HUDHELP_WasHelpForgotten__Fi(id)) && !(pGV->helpFlags[-id] & 0x8000)) {
        logged.value = 1;
    }
    return logged.value;
}
