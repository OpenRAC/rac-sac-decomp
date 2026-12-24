/* func_00116078 -- 36 bytes.
 *
 * A function of the boot executable at 0x00116078; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the current exception context, from the reader function that
 * D_001B1E94 holds.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__get_eh_context.c.
 */

extern void *(*D_001B1E94)(void);

void *func_00116078(void) {
    return D_001B1E94();
}
