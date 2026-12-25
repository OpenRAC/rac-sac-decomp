/* dl_mspace_calloc -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a cleared array from the memory space. A product that overflows
 * becomes the largest size, so that the allocation fails.
 *
 * Follows dlmalloc by Doug Lea, released to the public domain
 * (http://creativecommons.org/licenses/publicdomain).
 */

extern void *dl_mspace_malloc(void *msp, unsigned int bytes);
extern void *memset(void *dst, int value, unsigned int size);

void *dl_mspace_calloc(void *msp, unsigned int count, unsigned int elementSize)
{
    void *mem;
    unsigned int request = 0;

    if (count != 0) {
        request = count * elementSize;
        if (((count | elementSize) & ~0xFFFFU) && request / count != elementSize) {
            request = ~0U;
        }
    }
    mem = dl_mspace_malloc(msp, request);
    if (mem != 0) {
        memset(mem, 0, request);
    }
    return mem;
}
