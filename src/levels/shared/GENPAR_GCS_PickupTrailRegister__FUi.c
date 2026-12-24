/* GENPAR_GCS_PickupTrailRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GENPAR_FireRegister__FUi.c.
 *
 * Builds a 20-byte particle system description on the stack from a data
 * block and registers it.
 * Returns the index of the system.
 */

extern char D_L04_001650B0[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *out, unsigned int id, const void *data, int size, int first, int second, int third);
extern int PAR_RegisterSystem__FPC10PAR_System(void *system);

int GENPAR_GCS_PickupTrailRegister__FUi(unsigned int id)
{
    char local[32];
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(local, id, D_L04_001650B0, 20, 0, 2, 0);
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
