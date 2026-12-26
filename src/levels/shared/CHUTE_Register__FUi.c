/* CHUTE_Register__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a particle system with the given flags and registers it.
 * Returns the index of the system.
 *
 * Adapted from rac5-sm src/boot/GCSPAR_StreckRegisterParticleSystem__FUi.c.
 */

extern char D_L01_00173A38[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    void *, unsigned int, void *, int, int, int, int);
extern int PAR_RegisterSystem__FPC10PAR_System(void *);

int CHUTE_Register__FUi(unsigned int flags)
{
    char system[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        system, flags, D_L01_00173A38, 0x28, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(system);
}
