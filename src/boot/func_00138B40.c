/* func_00138B40 -- 28 bytes.
 *
 * A function of the boot executable at 0x00138B40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Resizes an allocation with func_00149C50 and returns the new one.
 * The third argument is ignored.
 */

extern void *func_00149C50(void *allocation, unsigned int size);

void *func_00138B40(void *allocation, unsigned int size, unsigned int type)
{
    return func_00149C50(allocation, size);
}
