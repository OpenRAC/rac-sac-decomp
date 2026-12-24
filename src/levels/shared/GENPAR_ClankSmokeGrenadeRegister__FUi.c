/* GENPAR_ClankSmokeGrenadeRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the clank smoke grenade particle system under the given id and
 * registers it.
 * Returns the index of the system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1882B0.c.
 */

extern char D_L01_001479D8[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    void *sys, unsigned int id, void *update, int count, int a4, int a5, int a6);
extern int PAR_RegisterSystem__FPC10PAR_System(const void *sys);

int GENPAR_ClankSmokeGrenadeRegister__FUi(unsigned int id)
{
    char local[32];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        local, id, D_L01_001479D8, 52, 0, 6, 0);
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
