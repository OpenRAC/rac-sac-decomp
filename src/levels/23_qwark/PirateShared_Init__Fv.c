/* PirateShared_Init__Fv -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers once the spore explosion, the dust particle system and the sound
 * that all pirates share.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct SporesplosionConfig;

extern unsigned char D_L23_0020CCC0;
extern int D_L23_0020CCC4;
extern int D_L23_0020CCC8;
extern const struct SporesplosionConfig D_L23_00244AF0;
extern const unsigned int D_L23_00244B80[];
extern SOUND_ASSET_HANDLE D_L23_00340C10[];
extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int primitive);
extern int Sporesplosion_Register__FUiPC19SporesplosionConfig(unsigned int material, const struct SporesplosionConfig *config);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

#define SET_MATERIAL DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

void PirateShared_Init__Fv(void)
{
    if (!D_L23_0020CCC0) {
        D_L23_0020CCC4 = Sporesplosion_Register__FUiPC19SporesplosionConfig(
            SET_MATERIAL(11, g_ParticleTextureHandles[234], 0, 0, 1, 1, 1, 3, 0, 0), &D_L23_00244AF0);
        D_L23_0020CCC8 = DUST_RegisterParticleSystem__FUi(
            SET_MATERIAL(11, g_ParticleTextureHandles[6], 0, 0, 1, 1, 0, 3, 0, 0));
        LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L23_00340C10, 0x602E1EE4, D_L23_00244B80, 1);
        D_L23_0020CCC0 = 1;
    }
}
