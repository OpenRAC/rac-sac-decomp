/* GENPAR_KingpinCaneFireRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a particle system from a static parameter block and registers it.
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/GENPAR_UVColorRotVelRegister__FUi.c.
 */

extern char D_L30_0013C720[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *sys, unsigned int arg, const void *data, int size, int first, int second, int third);
extern void PAR_RegisterSystem__FPC10PAR_System(const void *sys);

void GENPAR_KingpinCaneFireRegister__FUi(unsigned int arg) {
    char local[32];
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(local, arg, D_L30_0013C720, 48, 0, 6, 0);
    PAR_RegisterSystem__FPC10PAR_System(local);
}
