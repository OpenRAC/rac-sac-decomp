/* Create__11ApeInputMgr -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates an input device from the input manager's allocator and
 * constructs it.
 */

typedef struct ApeInputDevice ApeInputDevice;

typedef struct ApeAllocatorVtable {
    char pad_00[0x18];
    short allocDelta;                       /* 0x18 */
    short allocIndex;                       /* 0x1A */
    void *(*alloc)(void *self);             /* 0x1C */
} ApeAllocatorVtable;

typedef struct ApeAllocator {
    char pad_00[0x38];
    ApeAllocatorVtable *vtable;             /* 0x38 */
} ApeAllocator;

extern ApeAllocator *GetAllocator__11ApeInputMgr(void);
extern ApeInputDevice *__14ApeInputDevice(ApeInputDevice *self);

ApeInputDevice *Create__11ApeInputMgr(void)
{
    ApeAllocator *allocator = GetAllocator__11ApeInputMgr();
    ApeAllocatorVtable *vtable = allocator->vtable;
    ApeInputDevice *device;

    device = vtable->alloc((char *)allocator + vtable->allocDelta);
    if (device)
        __14ApeInputDevice(device);
    return device;
}
