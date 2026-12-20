/* Destroy__11ApeInputMgrP14ApeInputDevice -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the input device's virtual destructor without freeing, then returns
 * its memory to the input manager's allocator.
 */

typedef struct ApeAllocatorVtable {
    char pad_00[0x20];
    short freeDelta;                        /* 0x20 */
    short freeIndex;                        /* 0x22 */
    void (*free)(void *self, void *ptr);    /* 0x24 */
} ApeAllocatorVtable;

typedef struct ApeAllocator {
    char pad_00[0x38];
    ApeAllocatorVtable *vtable;             /* 0x38 */
} ApeAllocator;

typedef struct ApeInputDeviceVtable {
    char pad_00[0x18];
    short dtorDelta;                        /* 0x18 */
    short dtorIndex;                        /* 0x1A */
    void (*dtor)(void *self, int flags);    /* 0x1C */
} ApeInputDeviceVtable;

typedef struct ApeInputDevice {
    char pad_00[0x94];
    ApeInputDeviceVtable *vtable;           /* 0x94 */
} ApeInputDevice;

extern ApeAllocator *GetAllocator__11ApeInputMgr(void);

void Destroy__11ApeInputMgrP14ApeInputDevice(ApeInputDevice *device)
{
    ApeInputDeviceVtable *dvt = device->vtable;
    ApeAllocator *allocator;
    ApeAllocatorVtable *avt;

    dvt->dtor((char *)device + dvt->dtorDelta, 2);
    allocator = GetAllocator__11ApeInputMgr();
    avt = allocator->vtable;
    avt->free((char *)allocator + avt->freeDelta, device);
}
