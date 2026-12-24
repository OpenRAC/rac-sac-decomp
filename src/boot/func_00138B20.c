/* func_00138B20 -- 28 bytes.
 *
 * A function of the boot executable at 0x00138B20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates size bytes with func_00149C30, which calls malloc. The
 * second argument is ignored.
 */

extern void *func_00149C30(unsigned int size);

void *func_00138B20(unsigned int size, unsigned int type)
{
    return func_00149C30(size);
}
