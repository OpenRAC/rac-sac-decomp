/* func_00144E08 -- 32 bytes.
 *
 * A function of the boot executable at 0x00144E08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards to the boot routine at 0x001420F0.
 */

int func_001420F0(int, int, int, int);

int func_00144E08(int a, int b)
{
    return func_001420F0(a, b, 1, 0);
}
