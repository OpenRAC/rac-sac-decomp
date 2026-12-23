/* GCSPAR_RegisterEnemyBulletSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the glitter system used by enemy bullets with its own material, then
 * creates and registers the bullet system with the material the caller describes.
 */

typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef struct PAR_System {
    int words[8];
} PAR_System;

typedef int (*PAR_UpdateAndTesselate)(void *vertices, int count, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context);
typedef void (*PAR_UpdateOnly)(PAR_Group *group);

extern unsigned int D_L24_003A5AB0;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern unsigned int GCSPAR_RegisterGlitterSystem__FUi(unsigned int material);
extern int GCSPAR_EnemyBulletUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *vertices, int count, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context);
extern void GCSPAR_EnemyBulletUpdateOnly__FP9PAR_Group(PAR_Group *group);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, PAR_UpdateAndTesselate tesselate, int size,
    int first, int second, PAR_UpdateOnly update);
extern unsigned int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

unsigned int GCSPAR_RegisterEnemyBulletSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend)
{
    PAR_System system;
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        20, -2, 0, 0, 0, 1, 0, 3, 0, 0);
    D_L24_003A5AB0 = GCSPAR_RegisterGlitterSystem__FUi(material);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        layer, texture, zwrite, colorKey, 1, 1, bloom, blend, 10, 2);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material,
        GCSPAR_EnemyBulletUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext,
        40, 0, -1, GCSPAR_EnemyBulletUpdateOnly__FP9PAR_Group);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
