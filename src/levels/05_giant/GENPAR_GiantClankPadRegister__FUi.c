/* GENPAR_GiantClankPadRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GENPAR_FireRegister__FUi.c.
 *
 * Creates the giant clank pad particle system on the stack from a data
 * block, then registers it.
 */

extern char D_L05_000F0830[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *out, unsigned int id, const void *data, int size, int first, int second, int third);
extern void PAR_RegisterSystem__FPC10PAR_System(void *system);

void GENPAR_GiantClankPadRegister__FUi(unsigned int id)
{
    char local[32];
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(local, id, D_L05_000F0830, 44, 0, 2, 0);
    PAR_RegisterSystem__FPC10PAR_System(local);
}
