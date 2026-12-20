/* RoboRatchet_GetExtraContentSize__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a 6-word descriptor, calls GetTransientDataExtraSize, then stores the
 * 4-byte-aligned (field0 + extra) into a word of the module and returns it.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/Waitress_GetExtraContentSize__Fv.c.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L30_0025DF3C;

int RoboRatchet_GetExtraContentSize__Fv(void)
{
    int desc[6];
    int extra;
    int total;

    desc[1] = 4;
    desc[3] = 0x10;
    desc[2] = 0x1C;
    desc[4] = 0x1C;
    desc[0] = 0x1C;
    desc[5] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L30_0025DF3C = total;
    return total;
}
