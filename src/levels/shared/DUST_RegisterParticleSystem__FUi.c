/* DUST_RegisterParticleSystem__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates and registers the particle system of the dust, with its own material format.
 * Returns the index of the registered system.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Smoke_RegisterParticleSystem__FUi_L01.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;
typedef void PAR_ClearFunc(PAR_Group *group);
typedef int PAR_UpdateAndTesselateFunc(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

typedef struct PAR_System {
    char pad_00[0x10];                                          /* 0x00 */
    void (*translate)(PAR_Group *group, const VEC3 *offset);    /* 0x10 */
    char pad_14[0x0C];                                          /* 0x14 */
} PAR_System;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system,
    unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int kind, PAR_ClearFunc *clear);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern void PAR_Translate__H1Z13DUST_Particle_P9PAR_GroupPC4VEC3_v(PAR_Group *group, const VEC3 *offset);
extern int D_L01_0013F1D0(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

int DUST_RegisterParticleSystem__FUi(unsigned int material)
{
    PAR_System system;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system,
        DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10), 0),
        D_L01_0013F1D0, 0x50, 0, -1, 0);
    system.translate = PAR_Translate__H1Z13DUST_Particle_P9PAR_GroupPC4VEC3_v;
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
