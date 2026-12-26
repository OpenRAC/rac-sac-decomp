/* GENPAR_HoverCarDustRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the hover car dust particle system with the given flags and
 * registers it.
 *
 * Returns the index of the registered system.
 *
 * Adapted from rac5-sm src/boot/GCSPAR_StreckRegisterParticleSystem__FUi.c.
 */

extern char D_L26_000F3260[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    void *, unsigned int, void *, int, int, int, int);
extern int PAR_RegisterSystem__FPC10PAR_System(void *);

int GENPAR_HoverCarDustRegister__FUi(unsigned int arg)
{
    char system[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        system, arg, (void *)D_L26_000F3260, 0x34, 0, 6, 0);
    return PAR_RegisterSystem__FPC10PAR_System(system);
}
