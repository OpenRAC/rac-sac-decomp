/* NightWatchmanShared_PreUpdate__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the spotlight colour swing back and forth between two tints.
 */

typedef struct WatchmanVars {
    char pad_00[0x38];
    float tint;                             /* 0x38 */
    unsigned int color;                     /* 0x3C */
    float tintRate;                         /* 0x40 */
} WatchmanVars;

typedef struct Moby {
    char pad_00[0x58];
    WatchmanVars *vars;                     /* 0x58 */
} Moby;

extern void NightWatchmanRoot_PreUpdate__FP4Moby(Moby *moby);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int c0, unsigned int c1, float t);

void NightWatchmanShared_PreUpdate__FP4Moby(Moby *moby)
{
    WatchmanVars *vars;

    NightWatchmanRoot_PreUpdate__FP4Moby(moby);
    vars = moby->vars;
    vars->color = COLOR_Lerp__FUiUif(0xCC5555FF, 0xCC90FFFF, vars->tint);
    vars->tint += vars->tintRate;
    if (vars->tint < 0.0f) {
        vars->tint = 0.0f;
        vars->tintRate = -vars->tintRate;
    } else if (vars->tint > 1.0f) {
        vars->tint = 1.0f;
        vars->tintRate = -vars->tintRate;
    }
}
