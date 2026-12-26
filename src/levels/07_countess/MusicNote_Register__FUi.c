/* MusicNote_Register__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the vertex format, primitive type and texture wrap mode of the material, then creates
 * the music note particle system with it and registers the system.
 * Returns the index of the registered system.
 */

typedef struct PAR_System {
    int words[8];
} PAR_System;

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern unsigned int DRAW_SetMaterialTexWrap__FUi16DRAW_TexWrapMode(unsigned int material, int wrap);
extern int func_L07_1418A0(void *particles, int count,
    const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    int (*update)(void *, int, const struct PAR_Group *, const struct PAR_UpdateAndTesselateContext *),
    int size, int first, int second, void (*finish)(struct PAR_Group *));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

int MusicNote_Register__FUi(unsigned int material)
{
    PAR_System system;

    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 2);
    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    material = DRAW_SetMaterialTexWrap__FUi16DRAW_TexWrapMode(material, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, func_L07_1418A0, 0x10, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
