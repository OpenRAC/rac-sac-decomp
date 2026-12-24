/* EnergyField_Register__FUiPC17EnergyFieldConfig -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the material for the particles, then creates their particle system and
 * registers it.
 * Returns the index of the system. The parameter `config` is ignored.
 */

struct EnergyFieldConfig;

typedef struct PAR_System {
    int words[8];
} PAR_System;

extern char D_L28_000F63B8[];
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system, unsigned int material, const void *update, int size, int arg4, int arg5, int arg6);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

int EnergyField_Register__FUiPC17EnergyFieldConfig(unsigned int material, const struct EnergyFieldConfig *config)
{
    PAR_System system;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 6);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system, material, D_L28_000F63B8, 0x34, 0, 0, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
