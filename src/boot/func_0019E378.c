/* func_0019E378 -- 8 bytes.
 *
 * A function of the boot executable at 0x0019E378; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00115FC0, which calls the function held in a global pointer.
 */

extern void func_00115FC0(void);

void func_0019E378(void) {
    func_00115FC0();
}
