/* func_00182730 -- 100 bytes.
 *
 * A function of the boot executable at 0x00182730; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns a console setting of two bits: the top bits of the second byte of
 * the extended settings. When the console has no extended settings the result
 * is 0; when the console check succeeds it comes from a fixed table instead.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceScfGetSummerTime.c.
 */

struct ConfigWork {
    unsigned int config;
    unsigned char option;
};

extern unsigned char D_001CDA03[];
extern int func_001825A0(void);
extern void func_00190E10(unsigned int *config);
extern int func_00191070(unsigned char *config, int size, int offset);

unsigned char func_00182730(void)
{
    struct ConfigWork work;
    unsigned char result;

    if (func_001825A0() != 0) {
        result = D_001CDA03[0];
    } else {
        func_00190E10(&work.config);
        if (((work.config >> 13) & 7) == 0) {
            result = 0;
        } else {
            func_00191070(&work.option, 1, 1);
            result = work.option >> 6;
        }
    }
    return result;
}
