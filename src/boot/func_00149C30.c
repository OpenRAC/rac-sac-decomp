/* func_00149C30 -- 28 bytes.
 *
 * A function of the boot executable at 0x00149C30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates size bytes with malloc, which is malloc.
 */

extern void *malloc(unsigned int size);

void *func_00149C30(unsigned int size)
{
    return malloc(size);
}
