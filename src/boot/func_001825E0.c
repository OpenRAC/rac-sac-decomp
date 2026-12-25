/* func_001825E0 -- 96 bytes.
 *
 * A function of the boot executable at 0x001825E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the configured language: the stored value when func_001825A0 reports
 * that the console is a development unit, otherwise a field of the system
 * configuration. A configuration whose three-bit version field is zero has
 * only the one-bit language field, later ones have one of five bits. The
 * configuration is read once before the console check as well; that first
 * result is not used.
 */

extern unsigned char D_001CDA04[];
extern int func_001825A0(void);
extern void func_00190E10(unsigned int *config);

int func_001825E0(void)
{
    unsigned int config;
    int language;

    func_00190E10(&config);
    if (func_001825A0() != 0) {
        language = D_001CDA04[0];
    } else {
        func_00190E10(&config);
        if (((config >> 13) & 7) == 0)
            language = (config >> 4) & 1;
        else
            language = (config >> 16) & 0x1F;
    }
    return language;
}
