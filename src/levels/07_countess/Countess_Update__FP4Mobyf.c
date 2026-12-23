/* Countess_Update__FP4Mobyf -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the countess in step with her animation when that is enabled, then
 * updates her hair.
 */

typedef struct CountessVars {
    char pad_00[0xC8];
    unsigned char autoAnimMatching;  /* 0xC8 */
} CountessVars;

typedef struct Moby {
    char pad_00[0x58];
    CountessVars *vars;              /* 0x58 */
} Moby;

extern void Countess_MatchAnim__Fv(void);
extern void Countess_UpdateHair__FP4Moby(Moby *moby);

void Countess_Update__FP4Mobyf(Moby *moby, float dt)
{
    if (moby->vars->autoAnimMatching) {
        Countess_MatchAnim__Fv();
    }
    Countess_UpdateHair__FP4Moby(moby);
}
