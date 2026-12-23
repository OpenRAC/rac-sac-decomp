/* OperaMine_InitType__FP8MobyType -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the materials of the opera mine and registers its two decal ramps, its debris
 * and its two spark particle systems with them.
 */

typedef struct MobyType MobyType;
struct DECAL_CSRampConfig;

extern int g_ParticleTextureHandles[];
/* The type of the mines, kept for creating them. */
typedef struct MineType {
    MobyType *type;                 /* 0x00 */
} MineType;

extern MineType D_L18_00214274;
extern int D_L18_00214278;
extern int D_L18_0021427C;
extern int D_L18_00214280;
extern int D_L18_00214284;
extern int D_L18_00214288;
extern struct DECAL_CSRampConfig D_L18_00214368;
extern struct DECAL_CSRampConfig D_L18_00214418;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material, void (*update)(void *));
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(struct DECAL_CSRampConfig *config);
extern int DEBRIS_RegisterParticleSystem__FUi(unsigned int material);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);

#define SET_MATERIAL DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

void OperaMine_InitType__FP8MobyType(MobyType *type)
{
    D_L18_00214274.type = type;
    D_L18_00214278 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(
        SET_MATERIAL(0xE, g_ParticleTextureHandles[187], 0, 0, 1, 1, 0, 1, 6, 0), 0);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L18_00214368);
    D_L18_0021427C = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(
        SET_MATERIAL(0xF, g_ParticleTextureHandles[187], 0, 0, 1, 1, 0, 3, 6, 0), 0);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L18_00214418);
    D_L18_00214280 = DEBRIS_RegisterParticleSystem__FUi(
        SET_MATERIAL(0x13, g_ParticleTextureHandles[50], 0, 1, 1, 1, 0, 1, 10, 2));
    D_L18_00214284 = SPARK_RegisterParticleSystem__FUi(
        SET_MATERIAL(0x18, g_ParticleTextureHandles[6], 0, 0, 1, 1, 0, 2, 0, 0));
    D_L18_00214288 = SPARK_RegisterParticleSystem__FUi(
        SET_MATERIAL(0x19, g_ParticleTextureHandles[96], 0, 0, 1, 1, 0, 2, 0, 0));
}
