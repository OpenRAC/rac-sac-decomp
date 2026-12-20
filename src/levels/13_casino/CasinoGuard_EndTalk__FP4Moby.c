/* CasinoGuard_EndTalk__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the guard's talk animation: sets the flag byte in the animation
 * block and blends the guard onto its idle animation.
 */

struct CasinoGuardAnimInner {
    unsigned char pad_00[0xC];
    unsigned char *flag_0C;     /* 0x0C */
};

struct CasinoGuardAnimOuter {
    unsigned char pad_00[0x4];
    struct CasinoGuardAnimInner *inner_04;  /* 0x04 */
};

struct CasinoGuardData {
    unsigned char pad_00[0xE8];
    struct CasinoGuardAnimOuter *outer_E8;  /* 0xE8 */
};

struct CasinoGuardMoby {
    unsigned char pad_00[0x58];
    struct CasinoGuardData *data_58;        /* 0x58 */
};

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct CasinoGuardMoby *moby, unsigned int anim, float blend, int a, int b, float c);

void CasinoGuard_EndTalk__FP4Moby(struct CasinoGuardMoby *moby)
{
    struct CasinoGuardData *data = moby->data_58;

    *data->outer_E8->inner_04->flag_0C = 2;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.125f, 0, 1, 0.0f);
}
