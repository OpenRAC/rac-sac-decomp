/* func_00184578 -- 36 bytes.
 *
 * A function of the boot executable at 0x00184578; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stands in for a function of the disc library that this version does not
 * support: reports the illegal call and returns 2.
 */

extern const char D_00204770[];
extern void func_00193810(const char *format, ...);

int func_00184578(void)
{
    func_00193810(D_00204770);
    return 2;
}
