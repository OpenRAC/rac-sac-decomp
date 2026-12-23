/* Shutdown__11ApeInputMgr -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases every input device and shuts the manager down.
 */
struct ApeInputDevice;

extern void *GetAllocator__11ApeInputMgr(void);
extern struct ApeInputDevice *GetFirstObject__t12ApeTFreeList1Z14ApeInputDevice(void *list);
extern struct ApeInputDevice *GetNextObject__t12ApeTFreeList1Z14ApeInputDeviceP14ApeInputDevice(void *list,
                                                                                            struct ApeInputDevice *obj);
extern void Release__14ApeInputDevice(struct ApeInputDevice *device);
extern int _Shutdown__11ApeInputMgr(void);

int Shutdown__11ApeInputMgr(void)
{
    void *allocator = GetAllocator__11ApeInputMgr();
    struct ApeInputDevice *device;

    device = GetFirstObject__t12ApeTFreeList1Z14ApeInputDevice(allocator);
    while (device != 0) {
        struct ApeInputDevice *current = device;

        device = GetNextObject__t12ApeTFreeList1Z14ApeInputDeviceP14ApeInputDevice(allocator, current);
        Release__14ApeInputDevice(current);
    }
    _Shutdown__11ApeInputMgr();
    return 1;
}
