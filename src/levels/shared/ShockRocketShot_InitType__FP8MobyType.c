/* ShockRocketShot_InitType__FP8MobyType -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the smoke trail of the shock rocket shot, gives its trail materials
 * their texture, tracks the type as a projectile and finds its sound.
 */

typedef struct MobyType MobyType;
typedef struct SOUND_ASSET_HANDLE {
    unsigned int id[2];
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern unsigned int g_shockRocketShot_trail_mat;
extern unsigned int g_shockRocketShot_trail_mat2;
extern int D_L03_00296650;
extern SOUND_ASSET_HANDLE D_L03_003DABD0[];
extern const unsigned int D_L03_002D84F0[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int FIRESMOKETRAIL_RegisterSystem__FUi(unsigned int material);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void PROJECTILE_TrackMobyType__FP8MobyType(MobyType *type);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *list, int count);

void ShockRocketShot_InitType__FP8MobyType(MobyType *type)
{
    D_L03_00296650 = FIRESMOKETRAIL_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x10, g_ParticleTextureHandles[0x58], 0, 0, 1, 1, 0, 7, 0, 0));
    g_shockRocketShot_trail_mat = DRAW_SetMaterialTexHandle__FUii(g_shockRocketShot_trail_mat, g_ParticleTextureHandles[0x11C]);
    g_shockRocketShot_trail_mat2 = DRAW_SetMaterialTexHandle__FUii(g_shockRocketShot_trail_mat2, g_ParticleTextureHandles[0x11C]);
    PROJECTILE_TrackMobyType__FP8MobyType(type);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DABD0, 0xD9B13014, D_L03_002D84F0, 1);
}
