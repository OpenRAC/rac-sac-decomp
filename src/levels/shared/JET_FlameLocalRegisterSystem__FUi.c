/* JET_FlameLocalRegisterSystem__FUi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the jet flames that move with their owner, or returns the
 * number of the equal system that is registered already.
 */

typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef struct PAR_System {
    int words[8];                               /* 0x00 */
} PAR_System;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern int D_L10_0014D560(void *vertices, int count, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    int (*update)(void *vertices, int count, PAR_Group *group, const PAR_UpdateAndTesselateContext *context),
    int size, int flags, int limit, void (*finish)(PAR_Group *group));
extern int PAR_FindSystemID__FPC10PAR_System(const PAR_System *system);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

static __inline__ int FindOrRegister(const PAR_System *system)
{
    int id = PAR_FindSystemID__FPC10PAR_System(system);

    if (id == -1)
        return PAR_RegisterSystem__FPC10PAR_System(system);
    return id;
}

int JET_FlameLocalRegisterSystem__FUi(unsigned int material)
{
    PAR_System system;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 2);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, D_L10_0014D560, 0x28, 0, -1, 0);
    return FindOrRegister(&system);
}
