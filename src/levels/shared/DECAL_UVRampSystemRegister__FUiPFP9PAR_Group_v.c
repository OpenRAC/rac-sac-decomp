/* DECAL_UVRampSystemRegister__FUiPFP9PAR_Group_v -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a decal particle system with the module's fixed template and
 * registers it.
 * Returns the index of the system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1DFE40.c.
 */

extern char D_L01_0013CA70[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(void *system, unsigned int arg, void *update, int a3, int t0, int t1, void *callback);
extern int PAR_RegisterSystem__FPC10PAR_System(void *system);

int DECAL_UVRampSystemRegister__FUiPFP9PAR_Group_v(unsigned int arg, void *callback)
{
    char system[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(system, arg, D_L01_0013CA70, 0x48, 0, -1, callback);
    return PAR_RegisterSystem__FPC10PAR_System(system);
}
