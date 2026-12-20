/* HighStakesGBRussian_Init__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the Russian high-stakes game moby: sets its group visibility
 * mask, blends its animation to the first pose, and initializes the camera
 * fader for it. Reports success.
 */

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(char *moby, unsigned int anim, float blend, int flag, int one, float zero);
extern void CameraFader_Init__FP4Moby(char *moby);

int HighStakesGBRussian_Init__FP4Moby(char *moby)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb((unsigned short *)(moby + 0x74), 2, 0);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    CameraFader_Init__FP4Moby(moby);
    return 1;
}
