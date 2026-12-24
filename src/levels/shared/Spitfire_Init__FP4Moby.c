/* Spitfire_Init__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the inner whip material the texture of the spitfire.
 */

struct Moby;

extern int D_L01_0032556C;
extern unsigned int g_spitfireWhipInner;
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

int Spitfire_Init__FP4Moby(struct Moby *self)
{
    g_spitfireWhipInner = DRAW_SetMaterialTexHandle__FUii(g_spitfireWhipInner, D_L01_0032556C);
    return 1;
}
