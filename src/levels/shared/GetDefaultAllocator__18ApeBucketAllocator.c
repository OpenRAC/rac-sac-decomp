/* GetDefaultAllocator__18ApeBucketAllocator -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default bucket allocator, building the shared instance and registering its
 * teardown with atexit on the first call.
 */

typedef struct ApeBucketAllocator {
    const void *vtable;             /* 0x00 */
} ApeBucketAllocator;

extern char _vt$18ApeBucketAllocator[];
extern ApeBucketAllocator *_18ApeBucketAllocator$s_pDefaultAllocator;
extern ApeBucketAllocator D_FE_00226FF8;
extern int D_FE_00226FFC;
extern void D_FE_0009E268(void);
extern int atexit(void (*)(void));

static __inline__ ApeBucketAllocator *Construct(ApeBucketAllocator *self)
{
    if (self != 0)
        self->vtable = _vt$18ApeBucketAllocator;
    return self;
}

ApeBucketAllocator *GetDefaultAllocator__18ApeBucketAllocator(void)
{
    if (_18ApeBucketAllocator$s_pDefaultAllocator == 0) {
        if (D_FE_00226FFC == 0) {
            D_FE_00226FF8.vtable = _vt$18ApeBucketAllocator;
            D_FE_00226FFC = 1;
            atexit(D_FE_0009E268);
        }
        _18ApeBucketAllocator$s_pDefaultAllocator = Construct(&D_FE_00226FF8);
    }
    return _18ApeBucketAllocator$s_pDefaultAllocator;
}
