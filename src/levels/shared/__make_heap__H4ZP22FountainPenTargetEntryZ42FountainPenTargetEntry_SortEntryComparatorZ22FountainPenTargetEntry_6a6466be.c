/* __make_heap__H4ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparatorZ22FountainPenTargetEntryZi_X01X01X11PX21PX31_v -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a heap over an array of fountain pen targets by sifting down from the middle.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__make_heap__H3ZPUsZUsZi_X01X01PX11PX21_v.c.
 */

typedef union FountainPenTargetEntry {
    struct {
        void *target; /* 0x00 */
        float score;  /* 0x04 */
    } s;
    unsigned int word[2];
} FountainPenTargetEntry;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int FountainPenTargetEntry_SortEntryComparator;

extern void __adjust_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(
    FountainPenTargetEntry *first, int hole, int count, unsigned long value, FountainPenTargetEntry_SortEntryComparator comp);

/* The entry as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackEntry(FountainPenTargetEntry entry)
{
    return ((unsigned long)entry.word[1] << 32) | entry.word[0];
}

void __make_heap__H4ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparatorZ22FountainPenTargetEntryZi_X01X01X11PX21PX31_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry_SortEntryComparator comp, FountainPenTargetEntry *valueType, int *distanceType)
{
    int count = last - first;
    int index;

    if (count < 2)
        return;
    index = (count - 2) / 2;
    while (1) {
        __adjust_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(first, index, count, PackEntry(first[index]), 0);
        if (index == 0)
            return;
        index--;
    }
}
