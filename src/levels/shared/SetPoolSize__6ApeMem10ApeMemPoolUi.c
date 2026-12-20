/* SetPoolSize__6ApeMem10ApeMemPoolUi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the requested size for one ApeMem pool in the shared allocator
 * instance's per-pool size table.
 */

struct ApeMem;

extern struct ApeMem *Inst__3Ape(void);

struct ApeMem {
    unsigned char pad_00[0x18];
    unsigned int pool_size[1];      /* 0x18 indexed by pool */
};

void SetPoolSize__6ApeMem10ApeMemPoolUi(int pool, unsigned int size)
{
    struct ApeMem *mem = Inst__3Ape();

    mem->pool_size[pool] = size;
}
