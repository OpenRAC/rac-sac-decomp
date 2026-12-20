/* GetController__11ApeInputMgri -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the input device free list and returns the device whose port
 * number matches, or null when none does.
 */

struct ApeFreeList;

struct ApeInputDevice {
    char pad_00[0x98];
    unsigned char port;     /* 0x98 */
};

extern struct ApeFreeList *GetAllocator__11ApeInputMgr(void);
extern struct ApeInputDevice *GetFirstObject__t12ApeTFreeList1Z14ApeInputDevice(
    struct ApeFreeList *self);
extern struct ApeInputDevice *GetNextObject__t12ApeTFreeList1Z14ApeInputDeviceP14ApeInputDevice(
    struct ApeFreeList *self, struct ApeInputDevice *device);

struct ApeInputDevice *GetController__11ApeInputMgri(int port)
{
    struct ApeFreeList *list = GetAllocator__11ApeInputMgr();
    struct ApeInputDevice *device;

    for (device = GetFirstObject__t12ApeTFreeList1Z14ApeInputDevice(list);
         device != 0;
         device = GetNextObject__t12ApeTFreeList1Z14ApeInputDeviceP14ApeInputDevice(list, device)) {
        if (device->port == port) {
            return device;
        }
    }
    return 0;
}
