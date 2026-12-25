/* func_00182BD0 -- 8 bytes.
 *
 * A function of the boot executable at 0x00182BD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts the real-time-clock record at the pointer in place from Japanese
 * time, which the clock keeps, to Greenwich time, 540 minutes earlier.
 */

extern void func_00182B40(void *rtc, int minutes);

void func_00182BD0(void *rtc)
{
    func_00182B40(rtc, -540);
}
