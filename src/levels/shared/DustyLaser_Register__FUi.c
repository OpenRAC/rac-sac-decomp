/* DustyLaser_Register__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the material for the dusty laser beams and registers their
 * particle system.
 * Returns the index of the registered system.
 */

typedef struct PAR_System {
    int words[8];               /* 0x00 */
} PAR_System;

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef int PAR_UpdateAndTesselateFunc(void *particles, int count, const struct PAR_Group *group,
                                       const struct PAR_UpdateAndTesselateContext *context);
typedef void PAR_ClearFunc(struct PAR_Group *group);

extern PAR_UpdateAndTesselateFunc D_L01_00141DC0;
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialTexWrap__FUi16DRAW_TexWrapMode(unsigned int material, int wrap);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int second,
    PAR_ClearFunc *clear);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

int DustyLaser_Register__FUi(unsigned int material)
{
    PAR_System system;

    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 7);
    material = DRAW_SetMaterialTexWrap__FUi16DRAW_TexWrapMode(material, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, D_L01_00141DC0, 0x1C, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
