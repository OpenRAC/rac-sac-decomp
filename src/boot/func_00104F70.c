/* func_00104F70 -- 20 bytes.
 *
 * A function of the boot executable at 0x00104F70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rounds a value up to a multiple of the alignment, a power of two.
 */

unsigned int func_00104F70(unsigned int value, unsigned int alignment)
{
    unsigned int last = value - 1;

    return (last + alignment) & -alignment;
}
