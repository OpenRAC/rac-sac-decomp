/* GENPAR_QwarkBlasterSmokeRingRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GENPAR_FireRegister__FUi.c.
 *
 * Builds a 36-byte particle system description on the stack from a data
 * block and registers it.
 * Returns the index of the system.
 */

extern char D_L05_000F13B0[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *out, unsigned int id, const void *data, int size, int first, int second, int third);
extern int PAR_RegisterSystem__FPC10PAR_System(void *system);

int GENPAR_QwarkBlasterSmokeRingRegister__FUi(unsigned int id)
{
    char local[32];
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(local, id, D_L05_000F13B0, 36, 0, 6, 0);
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
