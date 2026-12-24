/* GCSPICKUP_Register__FUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the pickup particle system with its update-and-tesselate and
 * update-only callbacks, then registers it.
 * Returns the index of the system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0FE850.c.
 */

extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    char *system, unsigned int id, void (*update)(void), int size, int first, int second, void (*only)(void));
extern int PAR_RegisterSystem__FPC10PAR_System(char *system);

extern void GCSPICKUP_PickupUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void);
extern void GCSPICKUP_PickupUpdateOnly__FP9PAR_Group(void);

int GCSPICKUP_Register__FUi(unsigned int id)
{
    char local[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        local, id, GCSPICKUP_PickupUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext,
        0x38, 0, -1, GCSPICKUP_PickupUpdateOnly__FP9PAR_Group);
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
