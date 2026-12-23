/* Lvl01Tank_TypeInit__FP8MobyType -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion, the charge and laser effects and the sounds of the tank.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int D_L01_0026C4C8;
extern int D_L01_0026C4D0;
extern SOUND_ASSET_HANDLE G_lvl01TankSoundHandle[2];
extern const unsigned int D_L01_002AC890[2];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int EnergyCharge_Register__FUi(unsigned int material);
extern int DustyLaser_Register__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles,
                                                             unsigned int bank,
                                                             const unsigned int *ids, int count);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);

void Lvl01Tank_TypeInit__FP8MobyType(MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(21);
    D_L01_0026C4C8 = EnergyCharge_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            24, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 10, 0));
    D_L01_0026C4D0 = DustyLaser_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[36], 0, 0, 1, 1, 0, 3, 0, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(G_lvl01TankSoundHandle, 0x2560FE47,
                                                     D_L01_002AC890, 2);
}
