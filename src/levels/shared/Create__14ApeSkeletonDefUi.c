/* Create__14ApeSkeletonDefUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a skeleton definition from the class allocator and constructs it.
 */

struct ApeSkeletonDef;

struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void *(*func)(void *);      /* 0x4 */
};

struct ApeAllocator {
    char pad_00[0x38];
    struct VtblEntry *vtbl;     /* 0x38 */
};

extern struct ApeAllocator *GetAllocator__t14ApeTMemClassFL2Z14ApeSkeletonDefUi64(void);
extern struct ApeSkeletonDef *__14ApeSkeletonDefUi(void *mem, unsigned int count);

struct ApeSkeletonDef *Create__14ApeSkeletonDefUi(unsigned int count)
{
    struct ApeAllocator *alloc = GetAllocator__t14ApeTMemClassFL2Z14ApeSkeletonDefUi64();
    struct VtblEntry *e = &alloc->vtbl[3];
    return __14ApeSkeletonDefUi(e->func((char *)alloc + e->delta), count);
}
