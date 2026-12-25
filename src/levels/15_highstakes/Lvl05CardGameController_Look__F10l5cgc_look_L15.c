/* Lvl05CardGameController_Look__F10l5cgc_look -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects where the table camera looks and records whether the new place is three or more
 * places away from the old one.
 */

typedef struct CardGameVars {
    int unk_00;
    int look;               /* 0x04 */
    char pad_08[0x171];
    unsigned char lookFar; /* 0x179 */
} CardGameVars;

typedef struct Moby {
    char pad_00[0x58];
    CardGameVars *vars;     /* 0x58 */
} Moby;

extern Moby *D_L15_0025A1F4;

void Lvl05CardGameController_Look__F10l5cgc_look(int look)
{
    CardGameVars *vars = D_L15_0025A1F4->vars;
    int previous = vars->look;

    vars->look = look;
    vars->lookFar = __builtin_abs(look - previous) >= 3;
}
