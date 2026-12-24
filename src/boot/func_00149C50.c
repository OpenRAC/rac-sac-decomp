/* func_00149C50 -- 28 bytes.
 *
 * A function of the boot executable at 0x00149C50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Resizes an allocation with func_00188670 and returns the new one.
 */

extern void *func_00188670(void *allocation, unsigned int size);

void *func_00149C50(void *allocation, unsigned int size)
{
    return func_00188670(allocation, size);
}
