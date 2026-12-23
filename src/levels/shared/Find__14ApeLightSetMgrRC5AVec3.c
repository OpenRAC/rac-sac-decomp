/* Find__14ApeLightSetMgrRC5AVec3 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the light set free list and returns the first light set whose
 * bounding box contains the given position, or 0 if none does.
 */

struct AVec3;
struct ApeAABox;
struct ApeLightSet {
    char pad_00[0x10];      /* 0x00 */
    char bounds_10[1];      /* 0x10: ApeAABox */
};

extern void *GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(void);
extern struct ApeLightSet *GetFirstObject__t12ApeTFreeList1Z11ApeLightSet(void *list);
extern struct ApeLightSet *GetNextObject__t12ApeTFreeList1Z11ApeLightSetP11ApeLightSet(void *list,
                                                                                    struct ApeLightSet *light);
extern int Contains__C8ApeAABoxRC5AVec3(const struct ApeAABox *self, const struct AVec3 *pos);

struct ApeLightSet *Find__14ApeLightSetMgrRC5AVec3(const struct AVec3 *pos)
{
    struct ApeLightSet *light = GetFirstObject__t12ApeTFreeList1Z11ApeLightSet(
        GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32());

    while (light) {
        if ((unsigned char)Contains__C8ApeAABoxRC5AVec3((const struct ApeAABox *)light->bounds_10, pos))
            return light;
        light = GetNextObject__t12ApeTFreeList1Z11ApeLightSetP11ApeLightSet(
            GetAllocator__t14ApeTMemClassFL2Z11ApeLightSetUi32(), light);
    }
    return 0;
}
