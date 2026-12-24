/* func_00191458 -- 8 bytes.
 *
 * A function of the boot executable at 0x00191458; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * The same bytes are named close in rac5-sm-decomp; here three arguments are
 * passed.
 * Ported from OpenRAC/rac5-sm-decomp src/boot/close.c.
 */

/* func_00191458 .. (8 bytes).
 * Stub of the IOP/EE kernel file layer: always fails.
 * The arguments that func_0018EFA8 passes are ignored. */
int func_00191458(int fd, int off, int whence) {
    return -1;
}
