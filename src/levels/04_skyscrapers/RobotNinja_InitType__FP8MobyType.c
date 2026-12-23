/* RobotNinja_InitType__FP8MobyType -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle materials of the ninja (smoke spiral, electric line and
 * pickup trail) and starts tracking the skill points that are not yet earned.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_GCS_PickupTrailConfig GENPAR_GCS_PickupTrailConfig;

extern unsigned int g_ParticleTextureHandles[];
extern unsigned char g_skillPointTempData[];
extern unsigned int D_L04_0028AB7C;
extern unsigned int D_L04_0028AB80;
extern unsigned int D_L04_0028AB84;
extern char D_L04_0028AC20[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int NinjaSmokeSpiral_Register__FUi(unsigned int material);
extern unsigned int ElectricLine_Register__FUi(unsigned int material);
extern unsigned int GENPAR_GCS_PickupTrailRegister__FUi(unsigned int material);
extern void GENPAR_GCS_PickupTrailRefreshConfig__FP28GENPAR_GCS_PickupTrailConfigUi(
    GENPAR_GCS_PickupTrailConfig *config, unsigned int material);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

void RobotNinja_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x10, g_ParticleTextureHandles[0x68], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L04_0028AB84 = NinjaSmokeSpiral_Register__FUi(material);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x10, g_ParticleTextureHandles[0x48], 0, 0, 1, 0, 0, 3, 4, 0);
    D_L04_0028AB7C = ElectricLine_Register__FUi(material);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x10, g_ParticleTextureHandles[0xBB], 0, 0, 1, 1, 0, 3, 10, 2);
    D_L04_0028AB80 = GENPAR_GCS_PickupTrailRegister__FUi(material);
    GENPAR_GCS_PickupTrailRefreshConfig__FP28GENPAR_GCS_PickupTrailConfigUi(
        (GENPAR_GCS_PickupTrailConfig *)D_L04_0028AC20, material);

    if (!GLOBAL_GetFlagBit__FUiUc(0x19, 0)) {
        g_skillPointTempData[0xD] = 1;
        g_skillPointTempData[9] = 0;
    }
    if (!GLOBAL_GetFlagBit__FUiUc(0x19, 2)) {
        g_skillPointTempData[0xF] = 1;
    }
}
