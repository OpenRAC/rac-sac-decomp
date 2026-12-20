/* OperaButterfly_GetExtraContentSize__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a 4-word descriptor, calls GetTransientDataExtraSize, then stores the
 * 4-byte-aligned (desc[0] + extra) into a word of the module and returns it.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/Waitress_GetExtraContentSize__Fv.c.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L18_002141D4;

int OperaButterfly_GetExtraContentSize__Fv(void)
{
    int desc[4];
    int extra;
    int total;

    desc[1] = 0x20;
    desc[0] = 0x20;
    desc[2] = 8;
    desc[3] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L18_002141D4 = total;
    return total;
}
