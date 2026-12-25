/* ArenaLizardThugShot_InitType__FP8MobyType -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the shot's materials their textures, registers its explosion and streak
 * systems, stores the first moby and the end of its moby pool, has its mobys tracked
 * as projectiles and looks up its sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct MobyPointer {
    Moby *moby;                     /* 0x00 */
} MobyPointer;

extern int g_ParticleTextureHandles[];
extern unsigned int g_aLizardThugShotBullet_mat;
extern unsigned int g_aLizardThugShotCore_mat;
extern MobyPointer D_L03_00294C6C;
extern MobyPointer D_L03_00294C70;
extern int D_L03_00294C74;
extern SOUND_ASSET_HANDLE D_L03_003D6620[];
extern const unsigned int D_L03_002D4DB0[];

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void PROJECTILE_TrackMobyType__FP8MobyType(MobyType *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
                                                             const unsigned int *list, int count);

void ArenaLizardThugShot_InitType__FP8MobyType(MobyType *type)
{
    g_aLizardThugShotBullet_mat =
        DRAW_SetMaterialTexHandle__FUii(g_aLizardThugShotBullet_mat, g_ParticleTextureHandles[297]);
    g_aLizardThugShotCore_mat =
        DRAW_SetMaterialTexHandle__FUii(g_aLizardThugShotCore_mat, g_ParticleTextureHandles[22]);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(45);
    D_L03_00294C6C.moby = type->mobys;
    D_L03_00294C70.moby = type->mobys + type->numMobys;
    PROJECTILE_TrackMobyType__FP8MobyType(type);
    D_L03_00294C74 = STREAK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[288], 0, 0, 1, 0, 1, 3, 5, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D6620, 0xCA00C51D, D_L03_002D4DB0, 1);
}
