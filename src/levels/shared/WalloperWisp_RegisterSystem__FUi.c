/* WalloperWisp_RegisterSystem__FUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a particle system in a local context from one argument and two
 * callbacks, then registers it.
 *
 * Returns the index of the registered system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0FE850.c.
 */

struct PAR_System;

extern void D_L03_00183178(void);
extern void D_L03_00182E90(void);

extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    struct PAR_System *system, unsigned int arg, void (*callback)(void), int size, int flags, int limit,
    void (*finish)(void));
extern int PAR_RegisterSystem__FPC10PAR_System(struct PAR_System *system);

int WalloperWisp_RegisterSystem__FUi(unsigned int arg)
{
    char context[0x20];

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        (struct PAR_System *)context, arg, D_L03_00183178, 0x24, 0, -1, D_L03_00182E90);
    return PAR_RegisterSystem__FPC10PAR_System((struct PAR_System *)context);
}
