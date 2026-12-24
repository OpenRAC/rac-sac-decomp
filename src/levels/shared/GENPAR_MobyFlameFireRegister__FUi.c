/* GENPAR_MobyFlameFireRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the index of the registered system.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GENPAR_FireRegister__FUi.c.
 *
 * Builds a 56-byte particle system description on the stack from a data
 * block and registers it.
 */

extern char D_L01_0014AE28[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *out, unsigned int id, const void *data, int size, int first, int second, int third);
extern int PAR_RegisterSystem__FPC10PAR_System(void *system);

int GENPAR_MobyFlameFireRegister__FUi(unsigned int id)
{
    char local[32];
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(local, id, D_L01_0014AE28, 56, 0, 6, 0);
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
