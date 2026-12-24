/* func_00181038 -- 196 bytes.
 *
 * A function of the boot executable at 0x00181038; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the state of the running memory card command, waiting for its end in
 * mode 0. Returns 1 with the command number and result when it is complete, 0
 * while it runs and -1 when there is none. A completed command frees the
 * library for the next one.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcSync.c.
 */

extern int D_001CD8E0;
extern int D_001CD8E4;
extern int D_001CD8E8;
extern int D_0028C280;
extern int func_00190DB0(int);
extern int func_00190DA0(int);
extern int func_00190D80(int);

int func_00181038(int mode, int *code, int *result) {
    int r;
    unsigned int wait;
    if (D_001CD8E0 == 0)
        return -1;
    r = func_00190DB0(D_001CD8E8);
    if (r < 0) wait = 1; else wait = 0;
    if (mode == 0 && wait) {
        func_00190DA0(D_001CD8E8);
        wait = 0;
    }
    wait = (wait < 1);
    if (code != 0)
        *code = D_001CD8E0;
    if (wait) {
        D_001CD8E0 = 0;
        if (result != 0)
            *result = D_0028C280;
        func_00190D80(D_001CD8E4);
    }
    return wait;
}
