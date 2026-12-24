/* func_001826E0 -- 76 bytes.
 *
 * A function of the boot executable at 0x001826E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the configured time zone in minutes: the stored value D_001CDA00
 * when func_001825A0 reports that it is present, otherwise the signed field in
 * the upper 11 bits of the system configuration. The default of 540 minutes is
 * used when the three-bit field at bit 13 of the configuration is zero.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceScfGetTimeZone.c.
 */

extern int func_001825A0(void);
extern void func_00190E10(int *config);
extern short D_001CDA00[];

int func_001826E0(void)
{
    int config;
    int timezone;

    if (func_001825A0() != 0) {
        timezone = D_001CDA00[0];
    } else {
        func_00190E10(&config);
        timezone = config >> 21;
        if ((((unsigned int)config >> 13) & 7) == 0) {
            timezone = 540;
        }
    }
    return timezone;
}
