/* HUDHELP_WasShown__Fi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a help message was shown and not forgotten since. The ids are
 * negative.
 */

typedef struct GlobalVars {
    char pad_000[0x900];
    unsigned short helpViews[1];    /* 0x900 */
} GlobalVars;

extern GlobalVars *pGV;
extern int HUDHELP_WasHelpForgotten__Fi(int message);

typedef struct { unsigned char value; } BoolResult;

int HUDHELP_WasShown__Fi(int message)
{
    BoolResult shown;

    shown.value = 0;
    if (pGV->helpViews[-message] != 0)
        shown.value = !HUDHELP_WasHelpForgotten__Fi(message);
    return shown.value;
}
