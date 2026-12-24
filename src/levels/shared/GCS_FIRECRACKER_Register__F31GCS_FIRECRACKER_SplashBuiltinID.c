/* GCS_FIRECRACKER_Register__F31GCS_FIRECRACKER_SplashBuiltinID -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a built-in splash: refreshes its configuration and creates the
 * spark, streak and flash particle systems with their textured materials.
 */

typedef struct GCS_FIRECRACKER_SplashConfig GCS_FIRECRACKER_SplashConfig;

typedef struct GCS_FIRECRACKER_Part {
    int texture;                    /* 0x00 */
    unsigned int material;          /* 0x04 */
} GCS_FIRECRACKER_Part;

typedef struct GCS_FIRECRACKER_SplashBuiltin {
    GCS_FIRECRACKER_SplashConfig *config; /* 0x00 */
    GCS_FIRECRACKER_Part spark;     /* 0x04 */
    GCS_FIRECRACKER_Part streak;    /* 0x0C */
    GCS_FIRECRACKER_Part flash;     /* 0x14 */
} GCS_FIRECRACKER_SplashBuiltin;

typedef struct GCS_FIRECRACKER_Splash {
    int spark;                      /* 0x00 */
    int streak;                     /* 0x04 */
    int flash;                      /* 0x08 */
} GCS_FIRECRACKER_Splash;

extern GCS_FIRECRACKER_SplashBuiltin D_L24_0035D040[];
extern GCS_FIRECRACKER_Splash g_gcs_firecracker_splash[];
extern int g_ParticleTextureHandles[];

extern void GCS_FIRECRACKER_RefreshConfig__FP28GCS_FIRECRACKER_SplashConfig(GCS_FIRECRACKER_SplashConfig *config);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GCS_SPARK_RegisterSystem__FUi(unsigned int material);
extern int GCS_STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern int FLASH_OrientedRegisterSystem__FUi(unsigned int material);

void GCS_FIRECRACKER_Register__F31GCS_FIRECRACKER_SplashBuiltinID(int id)
{
    const GCS_FIRECRACKER_SplashBuiltin *builtin = &D_L24_0035D040[id];
    GCS_FIRECRACKER_Splash *splash = &g_gcs_firecracker_splash[id];
    int sparkTexture;
    int streakTexture;
    int flashTexture;
    unsigned int spark;
    unsigned int streak;
    unsigned int flash;

    GCS_FIRECRACKER_RefreshConfig__FP28GCS_FIRECRACKER_SplashConfig(builtin->config);
    sparkTexture = g_ParticleTextureHandles[builtin->spark.texture];
    streakTexture = g_ParticleTextureHandles[builtin->streak.texture];
    flashTexture = g_ParticleTextureHandles[builtin->flash.texture];
    spark = DRAW_SetMaterialTexHandle__FUii(builtin->spark.material, sparkTexture);
    streak = DRAW_SetMaterialTexHandle__FUii(builtin->streak.material, streakTexture);
    flash = DRAW_SetMaterialTexHandle__FUii(builtin->flash.material, flashTexture);
    splash->spark = GCS_SPARK_RegisterSystem__FUi(spark);
    splash->streak = GCS_STREAK_RegisterParticleSystem__FUi(streak);
    splash->flash = FLASH_OrientedRegisterSystem__FUi(flash);
}
