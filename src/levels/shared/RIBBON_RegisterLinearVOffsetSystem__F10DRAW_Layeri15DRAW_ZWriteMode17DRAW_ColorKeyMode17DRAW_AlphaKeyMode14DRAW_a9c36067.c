/* RIBBON_RegisterLinearVOffsetSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material and the particle system of the
 * linear ribbons with a texture offset along v.
 * Returns the index of the registered system.
 * Adapted from rac-sac-decomp src/levels/shared/RatchetShipExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode_e472bb4a_L04.c.
 */

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

/* What a particle system is made of; only the particle module looks inside. */
typedef struct PAR_System {
    int words[8];                           /* 0x00 */
} PAR_System;

typedef void PAR_ClearFunc(struct PAR_Group *group);
typedef int PAR_UpdateAndTesselateFunc(void *vertices, int vertexCount, const struct PAR_Group *group,
    const struct PAR_UpdateAndTesselateContext *context);

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer,
    int texture, int zWrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int vertFormat, int primType);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system,
    unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int kind, PAR_ClearFunc *clear);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern int D_L01_001680B8(void *vertices, int vertexCount, const struct PAR_Group *group,
    const struct PAR_UpdateAndTesselateContext *context);

int RIBBON_RegisterLinearVOffsetSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zWrite, int colorKey,
    int alphaKey, int bloom, int blend)
{
    PAR_System system;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(layer,
            texture, zWrite, colorKey, alphaKey, 0, bloom, blend, 7, 0),
        D_L01_001680B8, 0x20, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
