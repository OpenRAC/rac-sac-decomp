/* func_00149C70 -- 28 bytes.
 *
 * A function of the boot executable at 0x00149C70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases an allocation with func_00187828, which is free.
 */

extern void func_00187828(void *allocation);

void func_00149C70(void *allocation)
{
    func_00187828(allocation);
}
