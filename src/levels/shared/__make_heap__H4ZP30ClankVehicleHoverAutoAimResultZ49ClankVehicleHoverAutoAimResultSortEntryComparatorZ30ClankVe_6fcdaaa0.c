/* __make_heap__H4ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparatorZ30ClankVehicleHoverAutoAimResultZi_X01X01X11PX21PX31_v -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a heap over an array of auto-aim results by sifting down from the middle.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__make_heap__H3ZPUsZUsZi_X01X01PX11PX21_v.c.
 */

typedef union ClankVehicleHoverAutoAimResult {
    struct {
        void *target; /* 0x00 */
        float score;  /* 0x04 */
    } s;
    unsigned int word[2];
} ClankVehicleHoverAutoAimResult;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int ClankVehicleHoverAutoAimResultSortEntryComparator;

extern void __adjust_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(
    ClankVehicleHoverAutoAimResult *first, int hole, int count, unsigned long value, ClankVehicleHoverAutoAimResultSortEntryComparator comp);

/* The entry as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackEntry(ClankVehicleHoverAutoAimResult entry)
{
    return ((unsigned long)entry.word[1] << 32) | entry.word[0];
}

void __make_heap__H4ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparatorZ30ClankVehicleHoverAutoAimResultZi_X01X01X11PX21PX31_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResultSortEntryComparator comp, ClankVehicleHoverAutoAimResult *valueType, int *distanceType)
{
    int count = last - first;
    int index;

    if (count < 2)
        return;
    index = (count - 2) / 2;
    while (1) {
        __adjust_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(first, index, count, PackEntry(first[index]), 0);
        if (index == 0)
            return;
        index--;
    }
}
