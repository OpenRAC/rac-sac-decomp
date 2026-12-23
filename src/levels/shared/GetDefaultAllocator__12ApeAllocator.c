/* GetDefaultAllocator__12ApeAllocator -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default allocator, building the shared instance and registering its
 * teardown with atexit on the first call.
 */

typedef struct ApeAllocator {
    const void *vtable;             /* 0x00 */
} ApeAllocator;

extern char _vt$12ApeAllocator[];
extern ApeAllocator *_12ApeAllocator$s_pDefaultAllocator;
extern ApeAllocator D_FE_00226FF0;
extern int D_FE_00226FF4;
extern void D_FE_0009E128(void);
extern int atexit(void (*)(void));

static __inline__ ApeAllocator *Construct(ApeAllocator *self)
{
    if (self != 0)
        self->vtable = _vt$12ApeAllocator;
    return self;
}

ApeAllocator *GetDefaultAllocator__12ApeAllocator(void)
{
    if (_12ApeAllocator$s_pDefaultAllocator == 0) {
        if (D_FE_00226FF4 == 0) {
            D_FE_00226FF0.vtable = _vt$12ApeAllocator;
            D_FE_00226FF4 = 1;
            atexit(D_FE_0009E128);
        }
        _12ApeAllocator$s_pDefaultAllocator = Construct(&D_FE_00226FF0);
    }
    return _12ApeAllocator$s_pDefaultAllocator;
}
