/* HighStakesGBSexy_Init__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the first animation of this high-stakes game moby and sets up its camera
 * fader. Reports success.
 */

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(char *moby, unsigned int anim, float blend, int flag, int one, float zero);
extern void CameraFader_Init__FP4Moby(char *moby);

int HighStakesGBSexy_Init__FP4Moby(char *moby)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    CameraFader_Init__FP4Moby(moby);
    return 1;
}
