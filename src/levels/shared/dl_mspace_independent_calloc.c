/* dl_mspace_independent_calloc -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates several cleared elements of one size as separate blocks.
 *
 * Follows dlmalloc by Doug Lea, released to the public domain
 * (http://creativecommons.org/licenses/publicdomain).
 */

extern void **func_FE_0AB650(void *msp, unsigned int count, unsigned int *sizes, int options,
                             void **chunks);

void **dl_mspace_independent_calloc(void *msp, unsigned int count, unsigned int elementSize,
                                    void **chunks)
{
    unsigned int size = elementSize;

    return func_FE_0AB650(msp, count, &size, 3, chunks);
}
