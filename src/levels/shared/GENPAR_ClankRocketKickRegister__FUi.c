/* GENPAR_ClankRocketKickRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the rocket-kick particle system with the given flags and registers it.
 * Returns the index of the registered system.
 *
 * Adapted from rac5-sm src/boot/GCSPAR_StreckRegisterParticleSystem__FUi.c.
 */

extern char D_L01_00146C98[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    void *, unsigned int, void *, int, int, int, int);
extern int PAR_RegisterSystem__FPC10PAR_System(void *);

int GENPAR_ClankRocketKickRegister__FUi(unsigned int flags)
{
    char system[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        system, flags, D_L01_00146C98, 0x34, 0, 6, 0);
    return PAR_RegisterSystem__FPC10PAR_System(system);
}
