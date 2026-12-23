/* GCS_CreateParticleSystems__Fv -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems of the giant Clank level with their materials and
 * keeps the system handles in the level's global state.
 */

typedef struct GCS_Globals {
    char pad_00000[0x20];
    int enemyBulletSystem;          /* 0x00020 */
    int enemyBoltSystem;            /* 0x00024 */
    int playerBulletTrailSystem;    /* 0x00028 */
    int streckSystem;               /* 0x0002C */
    int flashSystem;                /* 0x00030 */
    char pad_00034[0x44038];
    int unk_4406C;                  /* 0x4406C */
} GCS_Globals;

typedef struct GCSPAR_StreckEmitterConfig GCSPAR_StreckEmitterConfig;

extern int g_ParticleTextureHandles[];
extern GCS_Globals g_gcs;
extern GCSPAR_StreckEmitterConfig D_L24_00221620;

extern void GCSPAR_Init__Fv(void);
extern void GCSPICKUP_Init__Fv(void);
extern int GCSPAR_RegisterEnemyBulletSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend);
extern int GCSPAR_RegisterEnemyBoltSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend);
extern int GCSPAR_RegisterPlayerBulletTrailSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend);
extern int GCSPAR_StreckRegisterParticleSystem__FUi(unsigned int material);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void GCS_FIRECRACKER_Init__Fv(void);
extern void GCSPAR_RefreshStreckConfig__FP26GCSPAR_StreckEmitterConfig(
    GCSPAR_StreckEmitterConfig *config);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);

void GCS_CreateParticleSystems__Fv(void)
{
    GCSPAR_Init__Fv();
    GCSPICKUP_Init__Fv();
    g_gcs.enemyBulletSystem = GCSPAR_RegisterEnemyBulletSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        15, g_ParticleTextureHandles[142], 1, 0, 0, 3);
    g_gcs.enemyBoltSystem = GCSPAR_RegisterEnemyBoltSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        16, g_ParticleTextureHandles[161], 0, 0, 0, 3);
    g_gcs.playerBulletTrailSystem = GCSPAR_RegisterPlayerBulletTrailSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        16, g_ParticleTextureHandles[139], 0, 0, 0, 3);
    g_gcs.streckSystem = GCSPAR_StreckRegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[138], 0, 0, 1, 1, 0, 1, 0, 0));
    g_gcs.flashSystem = FLASH_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            21, g_ParticleTextureHandles[89], 0, 1, 1, 1, 0, 3, 10, 2));
    GCS_FIRECRACKER_Init__Fv();
    GCSPAR_RefreshStreckConfig__FP26GCSPAR_StreckEmitterConfig(&D_L24_00221620);
    g_gcs.unk_4406C = 0;
}
