/* ReadAll__11ApeInputMgr -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Polls every live input device, then ends record mode when it was
 * pending.
 */

typedef struct ApeInputDevice ApeInputDevice;

typedef struct ApeInputDeviceVtable {
    char pad_00[0x20];
    short readDelta;                        /* 0x20 */
    short pad_22;                           /* 0x22 */
    void (*read)(void *self);               /* 0x24 */
} ApeInputDeviceVtable;

struct ApeInputDevice {
    char pad_00[0x94];
    ApeInputDeviceVtable *vtable;           /* 0x94 */
};

typedef struct ApeAllocator ApeAllocator;

extern ApeAllocator *GetAllocator__11ApeInputMgr(void *self);
extern ApeInputDevice *GetFirstObject__t12ApeTFreeList1Z14ApeInputDevice(ApeAllocator *list);
extern ApeInputDevice *GetNextObject__t12ApeTFreeList1Z14ApeInputDeviceP14ApeInputDevice(
    ApeAllocator *list, ApeInputDevice *device);
extern unsigned char D_FE_00248058[];
extern void SetRecordMode__11ApeInputMgrQ211ApeInputMgr11ERecordMode(int mode);

void ReadAll__11ApeInputMgr(void *self)
{
    ApeAllocator *list;
    ApeInputDevice *device;
    ApeInputDeviceVtable *vtable;

    list = GetAllocator__11ApeInputMgr(self);
    device = GetFirstObject__t12ApeTFreeList1Z14ApeInputDevice(list);
    while (device) {
        vtable = device->vtable;
        vtable->read((char *)device + vtable->readDelta);
        device = GetNextObject__t12ApeTFreeList1Z14ApeInputDeviceP14ApeInputDevice(list, device);
    }
    if (D_FE_00248058[0xC]) {
        D_FE_00248058[0xC] = 0;
        SetRecordMode__11ApeInputMgrQ211ApeInputMgr11ERecordMode(0);
    }
}
