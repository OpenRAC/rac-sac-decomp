/* GCSPAR_RegisterPlayerBulletTrailSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material and the particle system of the trails of the player's bullets and
 * registers the system.
 * Returns the index of the registered system.
 */

typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef struct PAR_System {
    int words[8];
} PAR_System;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GCSPAR_PlayerBulletTrailUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *out, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
extern void GCSPAR_PlayerBulletTrailUpdateOnly__FP9PAR_Group(PAR_Group *group);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    int (*tesselate)(void *out, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context),
    int particleSize, int first, int second, void (*update)(PAR_Group *group));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

int GCSPAR_RegisterPlayerBulletTrailSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend)
{
    PAR_System system;
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        layer, texture, zwrite, colorKey, 1, 1, bloom, blend, 9, 2);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, GCSPAR_PlayerBulletTrailUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext,
        0x20, 0, -1, GCSPAR_PlayerBulletTrailUpdateOnly__FP9PAR_Group);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
