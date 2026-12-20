/* PirateMelee_GetExtraContentSize__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a 10-word descriptor, calls GetTransientDataExtraSize, then stores the
 * 4-byte-aligned (field0 + extra) into a word of the module and returns it.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/Waitress_GetExtraContentSize__Fv.c.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L23_0020C808;

int PirateMelee_GetExtraContentSize__Fv(void)
{
    int desc[10];
    int extra;
    int total;

    desc[1] = 4;
    desc[2] = 0x20;
    desc[5] = 0x2C;
    desc[6] = 0xC;
    desc[8] = 0x28;
    desc[3] = 0;
    desc[4] = 0;
    desc[7] = 0;
    desc[9] = 0x40;
    desc[0] = 0x40;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L23_0020C808 = total;
    return total;
}
