/* SludgeArmor_Register__Fv -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the sludge armor's particle systems once: flying goo, scorch marks,
 * footprints and smoke.
 */

extern int D_L03_00297510;
extern int D_L03_00297514;
extern int D_L03_00297518;
extern int D_L03_0029751C;
extern int D_L03_00297520;
extern char D_L03_00297598[];
extern char D_L03_002975B8[];
extern char D_L03_00297658[];
extern char D_L03_00297678[];
extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void D_L03_0014FFA0(void *group);
extern void FlingyGoo_RegisterParticleSystem__FRiUiT0UiPFP9PAR_Group_v(int *system, unsigned int material, int *trailSystem, unsigned int trailMaterial, void (*update)(void *));
extern int ScorchMark_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(unsigned int material, void *config, void *volume, void (*update)(void *));
extern int Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(unsigned int material, void *config, void *volume, void (*update)(void *));
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(void *config);

void SludgeArmor_Register__Fv(void)
{
    if (D_L03_00297514 == -1) {
        unsigned int material;
        unsigned int trailMaterial;

        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[279], 0, 1, 1, 0, 1, 1, 6, 0);
        trailMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[281], 0, 0, 1, 0, 1, 1, 6, 0);
        FlingyGoo_RegisterParticleSystem__FRiUiT0UiPFP9PAR_Group_v(&D_L03_00297514, material, &D_L03_00297510, trailMaterial, 0);

        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[282], 0, 1, 1, 0, 1, 1, 6, 0);
        D_L03_00297518 = ScorchMark_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(material, D_L03_00297658, D_L03_002975B8, D_L03_0014FFA0);
        DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(D_L03_00297678);

        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[280], 0, 0, 1, 1, 1, 1, 6, 0);
        D_L03_0029751C = Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(material, D_L03_00297598, D_L03_002975B8, 0);

        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[60], 0, 1, 1, 1, 1, 1, 6, 0);
        D_L03_00297520 = Smoke_RegisterParticleSystem__FUi(material);
    }
}
