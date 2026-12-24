/* func_001995B0 -- 140 bytes.
 *
 * A function of the boot executable at 0x001995B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares the signature reported by the module service with the built-in one
 * and with an alternate one. Returns 0 when any two of the three agree and 1
 * otherwise.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/H_check.c.
 */

extern char D_00293428[];
extern const char D_001D0104[];
extern const char *D_001D01C4;
extern int func_00184670(const void *a, const void *b, unsigned int size);

int func_001995B0(void) {
    const char *built_in = D_001D0104;
    const char *reported = D_00293428;
    int result = 0;
    if (func_00184670(reported, built_in, 4) != 0) {
        if (func_00184670(reported, D_001D01C4, 4) != 0) {
            result = func_00184670(built_in, D_001D01C4, 4) != 0;
        }
    }
    return result;
}
