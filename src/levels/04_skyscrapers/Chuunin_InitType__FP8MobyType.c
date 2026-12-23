/* Chuunin_InitType__FP8MobyType -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems of this enemy: fire smoke, smoke spiral,
 * firecracker and footprints, each with its own material.
 */

typedef struct MobyType MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L04_00288EAC;
extern int D_L04_00288EB0;
extern int D_L04_00288EB8;
extern char D_L04_00289010[];
extern char D_L04_00289030[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int FIRESMOKE_RegisterSystem__FUi(unsigned int material);
extern int NinjaSmokeSpiral_Register__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(unsigned int material, void *ramp, void *circle, void (*callback)(void *group));

void Chuunin_InitType__FP8MobyType(MobyType *type)
{
    D_L04_00288EAC = FIRESMOKE_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, g_ParticleTextureHandles[88], 0, 1, 1, 1, 0, 7, 10, 2));
    D_L04_00288EB0 = NinjaSmokeSpiral_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x10, g_ParticleTextureHandles[104], 0, 1, 1, 1, 0, 1, 10, 0));
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
    D_L04_00288EB8 = Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x10, g_ParticleTextureHandles[320], 0, 0, 1, 1, 0, 3, 6, 0),
        D_L04_00289010, D_L04_00289030, 0);
}
