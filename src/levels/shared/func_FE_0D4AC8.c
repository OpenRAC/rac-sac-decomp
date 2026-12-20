/* func_FE_0D4AC8 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/IsT10K.c (commit 3470a58cb).
 */

/* Load the settings identifier on first use and test its T10K marker. */
extern signed char D_FE_0010C610[];
extern signed char *func_FE_0D4A58(void);

int func_FE_0D4AC8(void) {
    if (D_FE_0010C610[0] == 0) {
        func_FE_0D4A58();
    }
    return D_FE_0010C610[4] == 'T';
}
