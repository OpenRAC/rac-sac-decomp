/* func_00182660 -- 64 bytes.
 *
 * A function of the boot executable at 0x00182660; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the configured screen aspect: the stored value when func_001825A0
 * reports that the console is a development unit, otherwise the field of the
 * system configuration.
 */

extern unsigned char D_001CDA02[];
extern int func_001825A0(void);
extern void func_00190E10(unsigned int *config);

int func_00182660(void)
{
    unsigned int config;

    if (func_001825A0() != 0)
        return D_001CDA02[0];
    func_00190E10(&config);
    return (config >> 1) & 3;
}
