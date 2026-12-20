/* GCS_TestInit__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers three fan particle systems and stores their handles in
 * module globals.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_12F548.c.
 */

extern void *XPAR_RegisterFanParticleSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(int a0, int a1, int a2, int a3, int t0, int t1);
extern int D_L24_00227490;
extern int D_L24_0022749C;
extern void *D_L24_003A5BE8;
extern void *D_L24_003A5BEC;
extern void *D_L24_003A5BF0;

void GCS_TestInit__Fv(void)
{
    D_L24_003A5BE8 = XPAR_RegisterFanParticleSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(0xB, -3, 0, 0, 0, 3);
    D_L24_003A5BEC = XPAR_RegisterFanParticleSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(0x14, D_L24_00227490, 0, 0, 0, 3);
    D_L24_003A5BF0 = XPAR_RegisterFanParticleSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(0x18, D_L24_0022749C, 0, 0, 0, 1);
}
