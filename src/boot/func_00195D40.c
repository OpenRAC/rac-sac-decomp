/* func_00195D40 -- 140 bytes.
 *
 * A function of the boot executable at 0x00195D40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares the signature reported by the file server with the built-in one and
 * with an alternate one. Returns 0 when any two of the three agree and 1
 * otherwise.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/H_check.c.
 */

extern const char D_00292F68[];
extern const char D_001D0104[];
extern const char *D_001D01B8;
extern int func_00184670(const void *a, const void *b, unsigned int size);

int func_00195D40(void) {
    const char *reserved = D_001D0104;
    const char *requested = D_00292F68;
    int result = 0;
    if (func_00184670(requested, reserved, 4) != 0) {
        if (func_00184670(requested, D_001D01B8, 4) != 0) {
            result = func_00184670(reserved, D_001D01B8, 4) != 0;
        }
    }
    return result;
}
