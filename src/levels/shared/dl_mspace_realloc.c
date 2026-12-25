/* dl_mspace_realloc -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resizes a block of the memory space; a null block is a plain allocation.
 *
 * Follows dlmalloc by Doug Lea, released to the public domain
 * (http://creativecommons.org/licenses/publicdomain).
 */

extern void *dl_mspace_malloc(void *msp, unsigned int bytes);
extern void *func_FE_0AB238(void *msp, void *mem, unsigned int bytes);

void *dl_mspace_realloc(void *msp, void *mem, unsigned int bytes)
{
    if (mem == 0) {
        return dl_mspace_malloc(msp, bytes);
    }
    return func_FE_0AB238(msp, mem, bytes);
}
