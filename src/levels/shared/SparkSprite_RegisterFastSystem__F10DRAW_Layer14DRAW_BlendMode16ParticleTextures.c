/* SparkSprite_RegisterFastSystem__F10DRAW_Layer14DRAW_BlendMode16ParticleTextures -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the spark sprite particle system that draws with the given layer,
 * blend mode and particle texture.
 */

typedef struct {
    int words[8];
} PAR_System;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, const void *update, int size, int first, int second, int third);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern const char D_L01_00165458[];

int SparkSprite_RegisterFastSystem__F10DRAW_Layer14DRAW_BlendMode16ParticleTextures(int layer, int blend, int texture)
{
    PAR_System system;
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        layer, g_ParticleTextureHandles[texture], blend == 0, 1, 1, 1, 0, blend, 10, 2);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, D_L01_00165458, 0x40, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
