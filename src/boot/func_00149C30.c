/* func_00149C30 -- 28 bytes.
 *
 * A function of the boot executable at 0x00149C30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates size bytes with func_001877D8, which is malloc.
 */

extern void *func_001877D8(unsigned int size);

void *func_00149C30(unsigned int size)
{
    return func_001877D8(size);
}
