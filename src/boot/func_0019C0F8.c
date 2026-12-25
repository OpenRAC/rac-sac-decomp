/* func_0019C0F8 -- 52 bytes.
 *
 * A function of the boot executable at 0x0019C0F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a frequency to a period in bus clock ticks (147456000 per second).
 */

unsigned long func_0019C0F8(float frequency)
{
    return (unsigned long)(147456000.0f / frequency);
}
