/* FE.REL 0x0ABDA0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0ABDB0 (28 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

int dl_mspace_get_block_size__17ApePs2MemHeapCodePv(const void *block)
{
    if (block != 0) {
        /* The allocator stores the size and two status bits before the payload. */
        return ((const int *)block)[-1] & ~3;
    }
    return 0;
}
