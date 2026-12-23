/* ShardGun_InitType__FP8MobyType -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the dust and decal systems of the shard gun and looks its sounds up.
 */

struct MobyType;
struct PAR_Group;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int D_L03_00296190;
extern int D_L03_002961E8;
extern int D_L03_002961EC;
extern int D_L03_002962D0;
extern char D_L03_00296348[];
extern char D_L03_00296368[];
extern SOUND_ASSET_HANDLE D_L03_003DAA90;
extern SOUND_ASSET_HANDLE D_L03_003DAA98;
extern SOUND_ASSET_HANDLE D_L03_003DAAA0;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(void *config);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(void *volume);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material, void (*update)(struct PAR_Group *));
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

/* Looks a sound up in its bank and stores the handle. */
static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void ShardGun_InitType__FP8MobyType(struct MobyType *type)
{
    D_L03_00296190 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            24, g_ParticleTextureHandles[285], 0, 0, 1, 1, 0, 3, 10, 0));
    D_L03_002961E8 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[6], 0, 1, 1, 1, 0, 3, 10, 0));
    D_L03_002961EC = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 1, 10, 0));
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(D_L03_00296348);
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume(D_L03_00296368);
    D_L03_002962D0 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[275], 0, 0, 1, 1, 0, 1, 6, 0), 0);
    LoadSound(&D_L03_003DAA90, 0x78B3C499, 0x838258B5);
    LoadSound(&D_L03_003DAA98, 0x78B3C499, 0xAFC09108);
    LoadSound(&D_L03_003DAAA0, 0xAA2CD93E, 0x8FCE367C);
}
