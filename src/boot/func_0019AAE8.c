/* func_0019AAE8 -- 8 bytes.
 *
 * A function of the boot executable at 0x0019AAE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0019CC90, which sets up the address translation.
 */

extern int func_0019CC90(void);

void func_0019AAE8(void) {
    func_0019CC90();
}
