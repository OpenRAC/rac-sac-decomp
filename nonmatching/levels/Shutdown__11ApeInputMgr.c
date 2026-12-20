/* Shutdown__11ApeInputMgr -- 124 bytes. FE.REL 0x0A3CF0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x31; 8 of 31 words differ.
 * Retail copies the current device into a saved register at the top of the
 * loop body, passes that copy to the next-object lookup and to release, and
 * holds the lookup result in the other saved register until the loop end.
 * The compiled code keeps the device in the loop register and the next
 * value in the other saved register, copying back at the end. The call
 * order is the same as retail, but the call sites and their relocation
 * records shift. This is register assignment of loop-carried values.
 *
 * Releases every input device held by the manager's free-list allocator by
 * iterating the list, then runs the manager's own shutdown routine and
 * returns 1.
 *
 * Reopen with a loop that takes a separate current-element local at the
 * top, advances the iterator via the next lookup, and then releases the
 * current element, a form not among the while, for and explicit-first
 * variants already tried.
 */
struct ApeInputDevice;

extern void *GetAllocator__11ApeInputMgr(void);
extern struct ApeInputDevice *GetFirstObject__t12ApeTFreeList1Z14ApeInputDevice(void *list);
extern struct ApeInputDevice *GetNextObject__t12ApeTFreeList1Z14ApeInputDeviceP14ApeInputDevice(void *list,
                                                                                            struct ApeInputDevice *obj);
extern void Release__14ApeInputDevice(struct ApeInputDevice *device);
extern void _Shutdown__11ApeInputMgr(void);

int Shutdown__11ApeInputMgr(void)
{
    void *allocator = GetAllocator__11ApeInputMgr();
    struct ApeInputDevice *device;
    struct ApeInputDevice *next;

    for (device = GetFirstObject__t12ApeTFreeList1Z14ApeInputDevice(allocator); device; device = next) {
        next = GetNextObject__t12ApeTFreeList1Z14ApeInputDeviceP14ApeInputDevice(allocator, device);
        Release__14ApeInputDevice(device);
    }
    _Shutdown__11ApeInputMgr();
    return 1;
}
