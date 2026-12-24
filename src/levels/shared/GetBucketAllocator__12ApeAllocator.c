/* GetBucketAllocator__12ApeAllocator -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default bucket allocator.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

struct ApeBucketAllocator;

struct ApeBucketAllocator *GetDefaultAllocator__18ApeBucketAllocator(void);

struct ApeBucketAllocator *GetBucketAllocator__12ApeAllocator(void)
{
    return GetDefaultAllocator__18ApeBucketAllocator();
}
