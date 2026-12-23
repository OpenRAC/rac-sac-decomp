/* Init__18AcidFoodSplashType -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of splashes and the materials of their particles, then
 * refreshes and registers the decal they leave.
 */

typedef struct DECAL_CSRampConfig {
    char data[0x20];
} DECAL_CSRampConfig;

extern char D_L03_003DDEA8[];
extern char D_L03_002D9FA0[];
extern int g_ParticleTextureHandles[];
extern int D_L03_003D5AA8;
extern int D_L03_003D5AAC;
extern unsigned int splashmat1 __asm__("_Q210EffectType28Init__18AcidFoodSplashType.0$splashmat1");
extern unsigned int splashmat3 __asm__("_Q210EffectType28Init__18AcidFoodSplashType.1$splashmat3");
extern int D_L03_00296AA0;
extern int D_L03_00296AA4;
extern DECAL_CSRampConfig D_L03_00296C90[3][1];
extern char D_L03_00296CF0[];
extern int D_L03_00296A9C;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(DECAL_CSRampConfig *config);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(void *volume);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material, void *update);

/* The two splash materials differ only in layer, texture and format. */
static __inline__ int CreateSplashMaterial(int layer, int texture, int format)
{
    return DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(layer, texture, 0, 0, 1, 1, 0, 1, format, 0);
}

void Init__18AcidFoodSplashType(void)
{
    unsigned int i;
    unsigned int j;

    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L03_003DDEA8, D_L03_002D9FA0);
    if (D_L03_003D5AA8 == 0) {
        splashmat1 = CreateSplashMaterial(20, g_ParticleTextureHandles[279], 10);
        D_L03_003D5AA8 = 1;
    }
    D_L03_00296AA0 = DUST_RegisterParticleSystem__FUi(splashmat1);
    D_L03_00296AA4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, g_ParticleTextureHandles[284], 0, 0, 1, 0, 0, 1, 7, 0);
    if (D_L03_003D5AAC == 0) {
        splashmat3 = CreateSplashMaterial(7, g_ParticleTextureHandles[292], 6);
        D_L03_003D5AAC = 1;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++)
            DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L03_00296C90[i][j]);
    }
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume(D_L03_00296CF0);
    D_L03_00296A9C = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(splashmat3, 0);
}
