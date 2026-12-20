/* Find__14ApeLightSetMgrUi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the light set free list and returns the first light set whose
 * word at 0x30 equals the given value, or null when none does.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetFromID__14ApeLightSetMgrUc.c.
 */

struct ApeFreeList;

struct ApeLightSet {
    char pad_00[0x30];
    unsigned int id_30;     /* 0x30 */
};

extern struct ApeFreeList *GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(void);
extern struct ApeLightSet *GetFirstObject__t12ApeTFreeList1Z11ApeLightSet(struct ApeFreeList *self);
extern struct ApeLightSet *GetNextObject__t12ApeTFreeList1Z11ApeLightSetP11ApeLightSet(
    struct ApeFreeList *self, struct ApeLightSet *obj);

struct ApeLightSet *Find__14ApeLightSetMgrUi(unsigned int value)
{
    struct ApeLightSet *obj;

    obj = GetFirstObject__t12ApeTFreeList1Z11ApeLightSet(GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32());
    while (obj != 0) {
        if (obj->id_30 == value) {
            return obj;
        }
        obj = GetNextObject__t12ApeTFreeList1Z11ApeLightSetP11ApeLightSet(
            GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(), obj);
    }
    return 0;
}
