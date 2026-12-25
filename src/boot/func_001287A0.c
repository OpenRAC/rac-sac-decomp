/* func_001287A0 -- 48 bytes.
 *
 * A function of the boot executable at 0x001287A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies two unsigned 32-bit numbers to 64 bits, shifts the product right
 * and returns its low word.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/mult64andshift.c.
 */

int func_001287A0(unsigned int left, unsigned int right, int shift)
{
    unsigned long long product = (unsigned long long)left * right;
    return (int)(product >> shift);
}
