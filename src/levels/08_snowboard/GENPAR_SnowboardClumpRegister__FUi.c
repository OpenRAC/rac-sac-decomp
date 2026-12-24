/* GENPAR_SnowboardClumpRegister__FUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a particle system from a static parameter block, stores a
 * callback pointer in it and registers it.
 * Returns the index of the system.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/GENPAR_UVColorRotVelRegister__FUi.c.
 */

extern char D_L08_000E5118[];
extern char D_L08_000E57D8[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *sys, unsigned int arg, const void *data, int size, int first, int second, int third);
extern int PAR_RegisterSystem__FPC10PAR_System(const void *sys);

int GENPAR_SnowboardClumpRegister__FUi(unsigned int arg) {
    char local[32];
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(local, arg, D_L08_000E5118, 48, 0, 2, 0);
    *(void **)&local[0x10] = D_L08_000E57D8;
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
