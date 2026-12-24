/* ChuuninFireball_RegisterSpinWhipSystem__FUi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the vertex format and primitive type of the material, then creates
 * the chuunin fireball spin whip particle system with it and registers the system.
 * Returns the index of the system.
 */

typedef struct PAR_System {
    int words[8];
} PAR_System;

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void ChuuninFireballSpinner_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *particles, int count,
    const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    void (*update)(void *, int, const struct PAR_Group *, const struct PAR_UpdateAndTesselateContext *),
    int size, int first, int second, void (*finish)(struct PAR_Group *));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

int ChuuninFireball_RegisterSpinWhipSystem__FUi(unsigned int material)
{
    PAR_System system;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, ChuuninFireballSpinner_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext, 0x3C, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
