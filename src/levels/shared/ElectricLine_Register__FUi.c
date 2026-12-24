/* ElectricLine_Register__FUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the electric arcs, drawn with the given material.
 */

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef struct PAR_System {
    int words[8];                   /* 0x00 */
} PAR_System;

typedef int (*PAR_UpdateFn)(void *vertices, int vertexCount, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);

extern int D_L01_001429E0(void *vertices, int vertexCount, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, PAR_UpdateFn update, int particleSize, int headerSize, int limit, void (*release)(struct PAR_Group *group));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

int ElectricLine_Register__FUi(unsigned int material)
{
    PAR_System system;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 7), D_L01_001429E0, 0x3C, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
