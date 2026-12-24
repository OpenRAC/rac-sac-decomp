/* Level05CasinoController_SetCamFocusMoby__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the camera focus on a moby unless it already has a focus; tells whether
 * the moby was accepted.
 */

struct Moby;

typedef struct CasinoVars {
    char pad_00[0x14];
    struct Moby *camFocus;          /* 0x14 */
} CasinoVars;

typedef struct Moby {
    char pad_00[0x58];
    CasinoVars *vars;               /* 0x58 */
} Moby;

extern Moby *D_L13_0025F1CC;

int Level05CasinoController_SetCamFocusMoby__FP4Moby(Moby *moby)
{
    CasinoVars *vars = D_L13_0025F1CC->vars;

    if (vars->camFocus == 0) {
        vars->camFocus = moby;
        return 1;
    }
    return 0;
}
