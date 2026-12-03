/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00139A80.c.
 * Preserve the upstream notices accompanying the C source. */

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac2-decomp func_00126F00 (commit 1243c8ea) */
void func_00177628(char *dst, int n) {
    while (n-- != 0) {
        *dst++ = 0;
    }
}
