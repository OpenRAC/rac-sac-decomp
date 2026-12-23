/* func_L30_12B588 -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the particle system of the acid splats with a blended material on the layer of
 * the given depth.
 */

extern int g_ParticleTextureHandles[];
extern char AcidSplat_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    void *system, unsigned int material, const void *update, int size, int first, int second,
    int third);

static __inline__ int Clamp(int value, int low, int high)
{
    int top = value < high ? value : high;

    return top < low ? low : top;
}

void func_L30_12B588(void *system, int depth, int texture, int blend)
{
    int zwrite = blend == 0;
    int layer;
    unsigned int material;

    /* Depth 4 is the overlay, 0 to 3 count down from layer 19. */
    if (depth == 4) {
        layer = 9;
    } else {
        depth = Clamp(depth, 0, 3);
        layer = 19 - depth;
    }
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        layer, g_ParticleTextureHandles[texture], zwrite, 1, 1, 1, 0, blend, 6, 0);

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        system, material, AcidSplat_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext, 0x50, 0, -1, 0);
}
