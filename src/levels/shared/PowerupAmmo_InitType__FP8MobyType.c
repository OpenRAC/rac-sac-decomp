/* PowerupAmmo_InitType__FP8MobyType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the two glow materials of the ammo pickup their textures, remembers the
 * type and registers the firecracker effect it uses.
 */

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int g_powAmmoGlow1Mat;
extern unsigned int g_powAmmoGlow2Mat;
extern struct MobyType *D_L01_0026C728;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

void PowerupAmmo_InitType__FP8MobyType(struct MobyType *type)
{
    g_powAmmoGlow1Mat = DRAW_SetMaterialTexHandle__FUii(g_powAmmoGlow1Mat, g_ParticleTextureHandles[187]);
    g_powAmmoGlow2Mat = DRAW_SetMaterialTexHandle__FUii(g_powAmmoGlow2Mat, g_ParticleTextureHandles[27]);
    D_L01_0026C728 = type;
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(2);
}
