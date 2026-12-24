/* func_001727C0 -- 8 bytes.
 *
 * A function of the boot executable at 0x001727C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ignores its arguments and returns 0. The same bytes are named
 * UMD_checkState__Fb in rac5-sm-decomp; that signature does not apply here.
 * Ported from OpenRAC/rac5-sm-decomp src/boot/UMD_checkState__Fb.c.
 */

/* func_00170A60 passes its object and a time; both are ignored here. */
int func_001727C0(void *self, int delta) {
    return 0;
}
