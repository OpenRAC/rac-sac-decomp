/* sort_heap__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts a heap of hover auto-aim results in place: moves the largest one behind
 * the shrinking heap and sifts the displaced one down from the root.
 */

typedef struct AutoAimTargetInfo {
    char pad_00[0x4B];
    unsigned char type;         /* 0x4B */
} AutoAimTargetInfo;

typedef struct AutoAimTarget {
    char pad_00[0x40];
    AutoAimTargetInfo *info;    /* 0x40 */
} AutoAimTarget;

typedef union ClankVehicleHoverAutoAimResult {
    struct {
        AutoAimTarget *target;  /* 0x00 */
        float score;            /* 0x04 */
    } s;
    unsigned int word[2];
} ClankVehicleHoverAutoAimResult;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int ClankVehicleHoverAutoAimResultSortEntryComparator;

/* The entry as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackEntry(ClankVehicleHoverAutoAimResult entry)
{
    return ((unsigned long)entry.word[1] << 32) | entry.word[0];
}

extern void __adjust_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(
    ClankVehicleHoverAutoAimResult *first, int hole, int count, unsigned long value, ClankVehicleHoverAutoAimResultSortEntryComparator comp);

/* The entry an iterator refers to. */
static __inline__ ClankVehicleHoverAutoAimResult *Entry(ClankVehicleHoverAutoAimResult *const *it)
{
    return *it;
}

static __inline__ void PopHeapTo(ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResult *result, ClankVehicleHoverAutoAimResult value, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    *result = *Entry(&first);
    __adjust_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(first, 0, last - first, PackEntry(value), comp);
}

static __inline__ void PopHeap(ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    PopHeapTo(first, last - 1, last - 1, *(last - 1), comp);
}

void sort_heap__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    while (last - first > 1) {
        PopHeap(first, last--, 0);
    }
}
