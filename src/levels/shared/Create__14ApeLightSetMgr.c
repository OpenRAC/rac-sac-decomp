/* Create__14ApeLightSetMgr -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a light set from the class allocator and constructs it.
 */

struct ApeLightSet;

struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void *(*func)(void *);      /* 0x4 */
};

struct ApeAllocator {
    char pad_00[0x38];
    struct VtblEntry *vtbl;     /* 0x38 */
};

extern struct ApeAllocator *GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(void);
extern struct ApeLightSet *__11ApeLightSet(void *mem);

struct ApeLightSet *Create__14ApeLightSetMgr(void)
{
    struct ApeAllocator *alloc = GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32();
    struct VtblEntry *e = &alloc->vtbl[3];
    return __11ApeLightSet(e->func((char *)alloc + e->delta));
}
