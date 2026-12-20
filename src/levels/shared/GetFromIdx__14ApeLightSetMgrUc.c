/* GetFromIdx__14ApeLightSetMgrUc -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the light set free list from the first entry, stepping idx times
 * (counting a byte down from idx - 1 to 0xFF), and returns the entry reached,
 * or null when the list ends first.
 */

struct ApeFreeList;

struct ApeLightSet;

extern struct ApeFreeList *GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(void);
extern struct ApeLightSet *GetFirstObject__t12ApeTFreeList1Z11ApeLightSet(struct ApeFreeList *self);
extern struct ApeLightSet *GetNextObject__t12ApeTFreeList1Z11ApeLightSetP11ApeLightSet(
    struct ApeFreeList *self, struct ApeLightSet *obj);

struct ApeLightSet *GetFromIdx__14ApeLightSetMgrUc(unsigned char idx)
{
    unsigned char n;
    struct ApeLightSet *obj;

    n = idx;
    obj = GetFirstObject__t12ApeTFreeList1Z11ApeLightSet(GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32());
    if (obj != 0) {
        n = n - 1;
        if (n != 0xFF) {
            do {
                obj = GetNextObject__t12ApeTFreeList1Z11ApeLightSetP11ApeLightSet(
                    GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(), obj);
                if (obj == 0) {
                    break;
                }
                n = n - 1;
            } while (n != 0xFF);
        }
    }
    return obj;
}
