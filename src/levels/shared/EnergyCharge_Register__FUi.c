/* EnergyCharge_Register__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the index of the system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1882B0.c.
 *
 * Builds a 48-byte particle system description on the stack from a data
 * block and registers it.
 */

extern char D_L01_00143488[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *out, unsigned int id, const void *data, int size, int first, int second, int third);
extern int PAR_RegisterSystem__FPC10PAR_System(void *system);

int EnergyCharge_Register__FUi(unsigned int id)
{
    char local[32];
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(local, id, D_L01_00143488, 48, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
