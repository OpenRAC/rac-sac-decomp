/* Jack_GetExtraContentSize__Fv -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a 3-word descriptor, calls GetTransientDataExtraSize, then stores the
 * 4-byte-aligned (field0 + extra) into a word of the module and returns it.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/Waitress_GetExtraContentSize__Fv.c.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L10_0026E0B4;

int Jack_GetExtraContentSize__Fv(void)
{
    int desc[3];
    int extra;
    int total;

    desc[1] = 0x10;
    desc[0] = 0x10;
    desc[2] = 0x8;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L10_0026E0B4 = total;
    return total;
}
