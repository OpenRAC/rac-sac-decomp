/* func_001826A0 -- 60 bytes.
 *
 * A function of the boot executable at 0x001826A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the configured digital audio output switch: the stored value when
 * func_001825A0 reports that the console is a development unit, otherwise the
 * field of the system configuration.
 */

extern unsigned char D_001CDA05[];
extern int func_001825A0(void);
extern void func_00190E10(unsigned int *config);

int func_001826A0(void)
{
    unsigned int config;

    if (func_001825A0() != 0)
        return D_001CDA05[0];
    func_00190E10(&config);
    return config & 1;
}
