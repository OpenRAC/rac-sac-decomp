/* Confetti_Register__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the confetti particle system with the given flags and registers it.
 * Returns the index of the system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1882B0.c.
 */

extern char D_L01_00138B38[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    void *system, unsigned int flags, void *fn, int stride, int a4, int a5, int a6);
extern int PAR_RegisterSystem__FPC10PAR_System(void *system);

int Confetti_Register__FUi(unsigned int arg)
{
    char system[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        system, arg, D_L01_00138B38, 0x98, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(system);
}
