/* func_00149C70 -- 28 bytes.
 *
 * A function of the boot executable at 0x00149C70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases an allocation with free, which is free.
 */

extern void free(void *allocation);

void func_00149C70(void *allocation)
{
    free(allocation);
}
