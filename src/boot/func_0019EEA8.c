/* func_0019EEA8 -- 12 bytes.
 *
 * A function of the boot executable at 0x0019EEA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the start address D_001D1830 to func_00118320, which unlinks the
 * exception frame record registered for it.
 */

extern char D_001D1830[];
extern void *func_00118320(void *begin);

void func_0019EEA8(void) {
    func_00118320(D_001D1830);
}
