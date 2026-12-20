/* HitEnd__26HenchbotHighStakes_RunCard -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the moby attached to the run card into its hit animation and
 * marks its state byte.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_16A1C8.c.
 */

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(char *moby, unsigned int anim, float blend, int a, int b, float c);

void HitEnd__26HenchbotHighStakes_RunCard(char *self)
{
    char *moby = *(char **)(*(char **)(self + 0x4) + 0x10);

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    moby[0x46] = 2;
}
