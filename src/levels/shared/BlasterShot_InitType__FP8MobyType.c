/* BlasterShot_InitType__FP8MobyType -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads what every blaster shot shares: binds the bullet and trail textures,
 * finds the sound, registers the streak and spark particle systems once and
 * tracks the type as a projectile.
 */

typedef struct MobyType MobyType;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern unsigned int g_BlasterShot_bullet_mat;
extern unsigned int g_BlasterShot_bullet_mat2;
extern unsigned int g_BlasterShot_bullet_mat3;
extern unsigned int g_BlasterShot_trail_mat;
extern unsigned int g_BlasterShot_trail_mat2;
extern int D_L03_00295268;
extern int D_L03_0029526C;
extern int D_L03_00295270;
extern SOUND_ASSET_HANDLE D_L03_003D8898[1];
extern const unsigned int D_L03_002D6610[1];

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern int SparkSprite_RegisterFasterSystem__FUi(unsigned int material);
extern int SparkSpriteNew_RegisterParticleSystem__FUi(unsigned int material);
extern void PROJECTILE_TrackMobyType__FP8MobyType(MobyType *type);

void BlasterShot_InitType__FP8MobyType(MobyType *type)
{
    g_BlasterShot_bullet_mat = DRAW_SetMaterialTexHandle__FUii(g_BlasterShot_bullet_mat, g_ParticleTextureHandles[293]);
    g_BlasterShot_bullet_mat2 = DRAW_SetMaterialTexHandle__FUii(g_BlasterShot_bullet_mat2, g_ParticleTextureHandles[8]);
    g_BlasterShot_bullet_mat3 = DRAW_SetMaterialTexHandle__FUii(g_BlasterShot_bullet_mat3, g_ParticleTextureHandles[289]);
    g_BlasterShot_trail_mat = DRAW_SetMaterialTexHandle__FUii(g_BlasterShot_trail_mat, g_ParticleTextureHandles[315]);
    g_BlasterShot_trail_mat2 = DRAW_SetMaterialTexHandle__FUii(g_BlasterShot_trail_mat2, g_ParticleTextureHandles[315]);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D8898, 0xE997AD78, D_L03_002D6610, 1);
    if (D_L03_00295268 == -1) {
        D_L03_00295268 = STREAK_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x12, g_ParticleTextureHandles[94], 0, 0, 1, 1, 0, 3, 10, 0));
    }
    if (D_L03_0029526C == -1) {
        D_L03_0029526C = SparkSprite_RegisterFasterSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x12, g_ParticleTextureHandles[94], 0, 0, 1, 1, 0, 3, 10, 0));
    }
    if (D_L03_00295270 == -1) {
        D_L03_00295270 = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x14, g_ParticleTextureHandles[97], 0, 0, 1, 1, 0, 3, 10, 0));
    }
    PROJECTILE_TrackMobyType__FP8MobyType(type);
}
