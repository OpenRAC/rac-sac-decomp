/* Arena5Guard_GetExtraContentSize__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a 3-word descriptor, calls GetTransientDataExtraSize, then stores the
 * 4-byte-aligned (descriptor word 0 + extra) into a module word and returns it.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/Waitress_GetExtraContentSize__Fv.c.
 * Adapted from rac-sac-decomp src/levels/10_carnival/Jack_GetExtraContentSize__Fv.c.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L25_002997F0;

int Arena5Guard_GetExtraContentSize__Fv(void)
{
    int desc[3];
    int extra;
    int total;

    desc[2] = 0x4;
    desc[1] = 0;
    desc[0] = 0x4;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L25_002997F0 = total;
    return total;
}
