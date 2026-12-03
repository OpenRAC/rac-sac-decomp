/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012D528.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned int u32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124A28 (NTSC-U func_00124A28, commit 403f30a9) */
u32 *func_0019A610(u32 *p, u32 *end, u32 val) {
    while (*p != val && p < end) {
        p++;
    }
    return p < end ? p : 0;
}
