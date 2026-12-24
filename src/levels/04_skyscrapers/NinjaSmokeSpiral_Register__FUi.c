/* NinjaSmokeSpiral_Register__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the smoke-spiral particle system on the stack, then registers it.
 * Returns the index of the registered system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1882B0.c.
 */

struct PAR_System;

extern char D_L04_0016D490[];
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    struct PAR_System *sys, unsigned int id, void *fn, int a, int b, int c, int d);
extern int PAR_RegisterSystem__FPC10PAR_System(const struct PAR_System *sys);

int NinjaSmokeSpiral_Register__FUi(unsigned int id)
{
    char local[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        (struct PAR_System *)local, id, D_L04_0016D490, 0x3C, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System((const struct PAR_System *)local);
}
