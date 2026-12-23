/* SecurityLaserBeam_Init__Fv -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the line, dust and ribbon systems of the laser beams the first time
 * and creates the material of the beam.
 */

typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;
typedef int (*UpdateAndTesselate)(void *particles, int count, const PAR_Group *group,
                                  const PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern int D_L01_0026CEF8;          /* ribbon system */
extern int D_L01_0026CEFC;          /* second line system */
extern int D_L01_0026CF00;          /* first line system, -1 until registered */
extern int D_L01_0026CF04;          /* dust system */
extern unsigned int D_L01_003B31E4; /* beam material */

extern int Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *particles, int count, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend,
    UpdateAndTesselate update);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int DustyLaser_Register__FUi(unsigned int material);
extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int bloom, int blend);

void SecurityLaserBeam_Init__Fv(void)
{
    if (D_L01_0026CF00 == -1) {
        D_L01_0026CF00 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
            9, g_ParticleTextureHandles[7], 0, 1, 0, 3,
            Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
        D_L01_0026CEFC = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
            9, g_ParticleTextureHandles[7], 0, 1, 0, 3,
            Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
        D_L01_0026CF04 = DustyLaser_Register__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                16, g_ParticleTextureHandles[36], 0, 0, 1, 0, 0, 3, 0, 0));
    }
    if (D_L01_0026CEF8 == -1)
        D_L01_0026CEF8 = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
            7, g_ParticleTextureHandles[272], 0, 0, 0, 0, 1);
    D_L01_003B31E4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        13, g_ParticleTextureHandles[270], 0, 0, 1, 0, 0, 4, 0, 0);
}
