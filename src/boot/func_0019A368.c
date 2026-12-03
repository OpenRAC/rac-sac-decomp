/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012CD88.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;

extern s32 func_00191170(s32 arg0);

/* Reports whether flag 0x10000 is set for device 4. */
s32 func_0019A368(void) {
    if (func_00191170(4) & 0x10000) {
        return 1;
    } else {
        return 0;
    }
}
