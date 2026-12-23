/* func_L01_12D000 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the particle system of the teleporter ring with its material.
 */

typedef struct PAR_System PAR_System;
typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef int (*PAR_UpdateFn)(void *particles, int count, const PAR_Group *group,
                            const PAR_UpdateAndTesselateContext *context);
typedef void (*PAR_GroupFn)(PAR_Group *group);

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zWrite, int colorKey, int alphaKey, int wrap,
    int bloom, int blend, int format, int prim);
extern int TeleporterRing_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *particles, int count, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, PAR_UpdateFn update,
    int particleSize, int extraSize, int maxGroups, PAR_GroupFn init);
extern int D_L01_0032583C;

void func_L01_12D000(PAR_System *system)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        17, D_L01_0032583C, 0, 1, 1, 1, 0, 3, 6, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        system, material, TeleporterRing_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext,
        0x2C, 0, -1, 0);
}
