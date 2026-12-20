/* dl_mspace_create_with_base -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a memory space over the given base when the requested size is
 * inside the allowed range, and tags it. Returns 0 otherwise.
 */

struct DlMspace {
    char pad_000[0x1C4];    /* 0x000 */
    int tag_1C4;            /* 0x1C4 */
};

extern void func_FE_0A9A10();
extern struct DlMspace *func_FE_0AB858(void *base, unsigned int size);
extern unsigned int D_FE_0024848C;

void *dl_mspace_create_with_base(void *base, unsigned int size)
{
    struct DlMspace *msp = 0;
    unsigned int limit = 0x208;

    func_FE_0A9A10();
    if (limit < size && size < -(D_FE_0024848C + limit)) {
        msp = func_FE_0AB858(base, size);
        msp->tag_1C4 = 8;
    }
    return msp;
}
