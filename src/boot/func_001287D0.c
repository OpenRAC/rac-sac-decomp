/* func_001287D0 -- 20 bytes.
 *
 * A function of the boot executable at 0x001287D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Square root of a float.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/radfsqrt.c.
 */

float func_001287D0(float value)
{
    return __builtin_sqrtf(value);
}
