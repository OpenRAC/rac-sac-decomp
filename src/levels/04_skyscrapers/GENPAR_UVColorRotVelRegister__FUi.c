/* GENPAR_UVColorRotVelRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a particle system from a static parameter block and registers it.
 * Returns the index of the registered system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1882B0.c.
 */

extern char D_L04_00166430[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *sys, unsigned int arg, const void *data, int size, int first, int second, int third);
extern int PAR_RegisterSystem__FPC10PAR_System(const void *sys);

int GENPAR_UVColorRotVelRegister__FUi(unsigned int arg) {
    char local[32];
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(local, arg, D_L04_00166430, 52, 0, 6, 0);
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
