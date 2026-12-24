/* BlasterShared_InitMuzzleFlashOnce__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the three muzzle flash materials their textures.
 */

extern int g_ParticleTextureHandles[];
extern unsigned int g_BlasterShared_muzzle_mat;
extern unsigned int g_BlasterShared_muzzle_mat2;
extern unsigned int g_BlasterShared_muzzle_mat3;
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void BlasterShared_InitMuzzleFlashOnce__Fv(void)
{
    g_BlasterShared_muzzle_mat =
        DRAW_SetMaterialTexHandle__FUii(g_BlasterShared_muzzle_mat, g_ParticleTextureHandles[293]);
    g_BlasterShared_muzzle_mat2 =
        DRAW_SetMaterialTexHandle__FUii(g_BlasterShared_muzzle_mat2, g_ParticleTextureHandles[84]);
    g_BlasterShared_muzzle_mat3 =
        DRAW_SetMaterialTexHandle__FUii(g_BlasterShared_muzzle_mat3, g_ParticleTextureHandles[289]);
}
