/* GENPAR_UVColorRotVelGravRegister__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a particle system from the UV, colour, rotation, velocity and
 * gravity generator table and registers it.
 * Returns the index of the system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1882B0.c.
 */

extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    char *system, unsigned int id, char *table, int size, int first, int second, int third);
extern int PAR_RegisterSystem__FPC10PAR_System(char *system);

extern char D_L04_00167210[];

int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int id)
{
    char local[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        local, id, D_L04_00167210, 0x34, 0, 6, 0);
    return PAR_RegisterSystem__FPC10PAR_System(local);
}
