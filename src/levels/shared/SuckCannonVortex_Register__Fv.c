/* SuckCannonVortex_Register__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the loaded particle textures to the four materials of the suck cannon vortex.
 */

extern int g_ParticleTextureHandles[];
extern unsigned int g_suckCannonVortexMat;
extern unsigned int g_suckCannonCoronaMat;
extern unsigned int g_suckCannonDustMat1;
extern unsigned int g_suckCannonDustMat2;
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void SuckCannonVortex_Register__Fv(void)
{
    g_suckCannonVortexMat = DRAW_SetMaterialTexHandle__FUii(g_suckCannonVortexMat, g_ParticleTextureHandles[302]);
    g_suckCannonCoronaMat = DRAW_SetMaterialTexHandle__FUii(g_suckCannonCoronaMat, g_ParticleTextureHandles[40]);
    g_suckCannonDustMat1 = DRAW_SetMaterialTexHandle__FUii(g_suckCannonDustMat1, g_ParticleTextureHandles[300]);
    g_suckCannonDustMat2 = DRAW_SetMaterialTexHandle__FUii(g_suckCannonDustMat2, g_ParticleTextureHandles[301]);
}
