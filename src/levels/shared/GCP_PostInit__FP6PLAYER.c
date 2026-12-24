/* GCP_PostInit__FP6PLAYER -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the rocket particle effect and its two configurations the first
 * time, then finds the giant Clank sounds and refreshes a shared material.
 */

typedef struct PLAYER PLAYER;
typedef struct GENPAR_QwarkRocketConfig GENPAR_QwarkRocketConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int D_L05_0020338C;
extern GENPAR_QwarkRocketConfig D_L05_002032E0;
extern GENPAR_QwarkRocketConfig D_L05_00203338;
extern const unsigned int D_L05_00238360[];
extern const unsigned int D_L05_00238368[];
extern unsigned int D_L05_0033695C;
extern unsigned int D_L05_0033696C;
extern int g_ParticleTextureHandles[];
extern SOUND_ASSET_HANDLE G_gcpSoundHandle[];
extern SOUND_ASSET_HANDLE g_gcpMeleeSoundHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_QwarkRocketRegister__FUi(unsigned int material);
extern void GENPAR_QwarkRocketRefreshConfig__FP24GENPAR_QwarkRocketConfigUi(GENPAR_QwarkRocketConfig *config, unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void GCP_PostInit__FP6PLAYER(PLAYER *self)
{
    if (D_L05_0020338C == -1) {
        unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x16, g_ParticleTextureHandles[82], 0, 0, 1, 0, 0, 3, 10, 0);

        D_L05_0020338C = GENPAR_QwarkRocketRegister__FUi(material);
        GENPAR_QwarkRocketRefreshConfig__FP24GENPAR_QwarkRocketConfigUi(&D_L05_002032E0, material);
        GENPAR_QwarkRocketRefreshConfig__FP24GENPAR_QwarkRocketConfigUi(&D_L05_00203338, material);
    }
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(G_gcpSoundHandle, 0x6DBE0EA3, D_L05_00238360, 2);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_gcpMeleeSoundHandles, 0xAA2CD93E, D_L05_00238368, 2);
    D_L05_0033695C = DRAW_SetMaterialTexHandle__FUii(D_L05_0033695C, g_ParticleTextureHandles[294]);
    D_L05_0033696C = D_L05_0033695C;
}
