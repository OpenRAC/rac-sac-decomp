/* func_00138B60 -- 28 bytes.
 *
 * A function of the boot executable at 0x00138B60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases an allocation with func_00149C70, which calls free. The
 * second argument is ignored.
 */

extern void func_00149C70(void *allocation);

void func_00138B60(void *allocation, unsigned int type)
{
    func_00149C70(allocation);
}
