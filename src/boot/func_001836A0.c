/* func_001836A0 -- 152 bytes.
 *
 * A function of the boot executable at 0x001836A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends command 14 to the server of D_001CEC10 and returns the first word of
 * the reply, read through the uncached address. Returns 0 when the pre-check
 * or the call fails. Releases the semaphore D_001CDA68 after the call.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdNcmdDiskReady.c.
 */

extern int D_001CEC10[];
extern int D_001CDAC0[];
extern int D_001CDA68;

extern int _sceCd_ncmd_prechk(int);
extern int func_00194BF8(void *, unsigned int, int, void *, void *, void *, int, void *, void *);
extern int func_00190D80(int);

int func_001836A0(void) {
    int r;

    if (_sceCd_ncmd_prechk(2) == 0) {
        return 0;
    }
    if (func_00194BF8(D_001CEC10, 0xE, 0, 0, 0, D_001CDAC0, 4, 0, 0) < 0) {
        func_00190D80(D_001CDA68);
        return 0;
    }
    r = *(int *)((unsigned int)D_001CDAC0 | 0x20000000);
    func_00190D80(D_001CDA68);
    return r;
}
