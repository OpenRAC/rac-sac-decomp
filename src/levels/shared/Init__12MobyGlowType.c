/* Init__12MobyGlowType -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the common glow material its texture.
 */

extern int D_L01_0032570C;
extern unsigned int D_L01_003B1240;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void Init__12MobyGlowType(void *self)
{
    D_L01_003B1240 = DRAW_SetMaterialTexHandle__FUii(D_L01_003B1240, D_L01_0032570C);
}
