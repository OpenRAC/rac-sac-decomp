/* GCS_FIRESMOKETRAIL_RegisterSystem__FUi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the vertex format and the primitive type of the material, then creates and
 * registers the particle system of the fire smoke trails.
 * Returns the index of the system.
 */

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

/* What a particle system is made of; only the particle module looks inside. */
typedef struct PAR_System {
    int words[8];                           /* 0x00 */
} PAR_System;

typedef void PAR_ClearFunc(struct PAR_Group *group);
typedef int PAR_UpdateAndTesselateFunc(void *unused, int unusedCount, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system,
    unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int kind, PAR_ClearFunc *clear);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern int GCS_FIRESMOKETRAIL_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *unused, int unusedCount, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);

int GCS_FIRESMOKETRAIL_RegisterSystem__FUi(unsigned int material)
{
    PAR_System system;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 2);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system,
        material, GCS_FIRESMOKETRAIL_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext, 0x38, 0, 2, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
