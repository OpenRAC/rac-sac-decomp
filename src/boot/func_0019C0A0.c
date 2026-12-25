/* func_0019C0A0 -- 84 bytes.
 *
 * A function of the boot executable at 0x0019C0A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a period in bus clock ticks (147456000 per second) to a frequency.
 */

float func_0019C0A0(unsigned long ticks)
{
    return 147456000.0f / (float)ticks;
}
