/* GetFromID__14ApeLightSetMgrUc -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the light set free list and returns the light set whose id matches,
 * or null when none does.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetController__11ApeInputMgri.c.
 */

struct ApeFreeList;

struct ApeLightSet {
    char pad_00[0x4C];
    unsigned char id_4C;    /* 0x4C */
};

extern struct ApeFreeList *GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(void);
extern struct ApeLightSet *GetFirstObject__t12ApeTFreeList1Z11ApeLightSet(struct ApeFreeList *self);
extern struct ApeLightSet *GetNextObject__t12ApeTFreeList1Z11ApeLightSetP11ApeLightSet(
    struct ApeFreeList *self, struct ApeLightSet *obj);

struct ApeLightSet *GetFromID__14ApeLightSetMgrUc(unsigned char id)
{
    struct ApeLightSet *obj;

    obj = GetFirstObject__t12ApeTFreeList1Z11ApeLightSet(GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32());
    while (obj != 0) {
        if (obj->id_4C == id) {
            return obj;
        }
        obj = GetNextObject__t12ApeTFreeList1Z11ApeLightSetP11ApeLightSet(
            GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(), obj);
    }
    return 0;
}
