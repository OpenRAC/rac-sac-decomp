/* DECAL_RampSystemRegister__FUiPFP9PAR_Group_v -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a particle system with the ramp update callback and the given
 * draw callback, then registers it.
 * Returns the index of the system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1DFE40.c.
 */

extern char D_L01_0013C3E0[];

extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    char *sys, unsigned int id, char *update, int a, int b, int c, void *draw);
extern int PAR_RegisterSystem__FPC10PAR_System(char *sys);

int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int id, void *draw)
{
    char sys[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        sys, id, D_L01_0013C3E0, 0x38, 0, -1, draw);
    return PAR_RegisterSystem__FPC10PAR_System(sys);
}
