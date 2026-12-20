/* Klunk_GetExtraContentSize__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a 9-word descriptor, calls GetTransientDataExtraSize, then stores the
 * 4-byte-aligned (field0 + extra) into a word of the module and returns it.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/Waitress_GetExtraContentSize__Fv.c.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L30_0025D8AC;

int Klunk_GetExtraContentSize__Fv(void)
{
    int desc[9];
    int extra;
    int total;

    desc[1] = 0x4;
    desc[2] = 0x20;
    desc[7] = 0x48;
    desc[8] = 0x44;
    desc[3] = 0x68;
    desc[5] = 0x78;
    desc[4] = 0x68;
    desc[0] = 0x78;
    desc[6] = 0x0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L30_0025D8AC = total;
    return total;
}
