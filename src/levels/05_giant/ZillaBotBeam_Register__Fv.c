/* ZillaBotBeam_Register__Fv -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the line and decal particle systems that draw the giant robot's beam.
 */

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef void (*LineUpdateFn)(void *data, int count, const struct PAR_Group *group,
                             const struct PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern int D_L05_00203A90;
extern int D_L05_00203A94;
extern int D_L05_00203A98;
extern int D_L05_00203A9C;
extern int D_L05_00203AA0;
extern int D_L05_00203AA4;
extern int D_L05_00203AA8;
extern unsigned char D_L05_00203AAC;
extern char D_L05_00203B20[];
extern char D_L05_00203C40[];
extern char D_L05_00203CF0[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *data, int count, const struct PAR_Group *group,
    const struct PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, LineUpdateFn update);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material,
                                                        void (*callback)(struct PAR_Group *));
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(void *config);

void ZillaBotBeam_Register__Fv(void)
{
    D_L05_00203A98 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        14, g_ParticleTextureHandles[7], 0, 0, 0, 3,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L05_00203A90 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        14, g_ParticleTextureHandles[284], 0, 0, 0, 3,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L05_00203A94 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        14, g_ParticleTextureHandles[257], 0, 0, 0, 1,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L05_00203A9C = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        14, g_ParticleTextureHandles[187], 0, 0, 0, 1,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);

    D_L05_00203AA0 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            14, g_ParticleTextureHandles[271], 0, 0, 1, 1, 0, 1, 6, 0),
        0);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(D_L05_00203B20);

    D_L05_00203AA4 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            14, g_ParticleTextureHandles[187], 0, 0, 1, 1, 0, 1, 6, 0),
        0);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(D_L05_00203C40);

    D_L05_00203AA8 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            15, g_ParticleTextureHandles[187], 0, 0, 1, 1, 0, 3, 6, 0),
        0);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(D_L05_00203CF0);

    D_L05_00203AAC = 0;
}
