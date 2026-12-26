/* MootatorSpinner_Register__FUi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the Mootator spinners, turning cards that fly off, fall
 * and fade.
 */

/* What a particle system is made of; only the particle module looks inside. */
typedef struct PAR_System {
    int words[8];                           /* 0x00 */
} PAR_System;

typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;
typedef struct PAR_Group PAR_Group;
typedef void PAR_ClearFunc(PAR_Group *group);
typedef int PAR_UpdateAndTesselateFunc(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);

extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system,
    unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int kind, PAR_ClearFunc *clear);

extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern int func_L30_11BAC0(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

void MootatorSpinner_Register__FUi(unsigned int material)
{
    PAR_System system;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system,
        material, func_L30_11BAC0, 0x3C, 0, -1, 0);
    PAR_RegisterSystem__FPC10PAR_System(&system);
}
