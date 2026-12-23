/* VehicleMissile_TypeInit__FP8MobyType -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the auto-aim settings of the hover vehicle, then registers the explosion, dust and smoke
 * effects of the missile.
 */

struct MobyType;
struct ClankVehicleHoverAutoAimConfig;

extern int g_ParticleTextureHandles[];
extern int D_L26_00204078;
extern int D_L26_0020407C;
extern struct ClankVehicleHoverAutoAimConfig D_L26_00204080;
extern void ClankVehicleHoverAutoAimConfig_Refresh__FP30ClankVehicleHoverAutoAimConfig(struct ClankVehicleHoverAutoAimConfig *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture,
    int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);

void VehicleMissile_TypeInit__FP8MobyType(struct MobyType *type)
{
    ClankVehicleHoverAutoAimConfig_Refresh__FP30ClankVehicleHoverAutoAimConfig(&D_L26_00204080);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(3);
    D_L26_00204078 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x15, g_ParticleTextureHandles[84], 0, 0, 1, 1, 0, 1, 10, 0));
    D_L26_0020407C = Smoke_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x14, g_ParticleTextureHandles[102], 0, 1, 1, 1, 0, 1, 6, 0));
}
