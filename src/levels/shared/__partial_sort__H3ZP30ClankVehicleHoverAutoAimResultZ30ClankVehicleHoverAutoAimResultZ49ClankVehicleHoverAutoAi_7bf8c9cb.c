/* __partial_sort__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X01PX11X21_v -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the smallest hover auto-aim results of a range into its first part,
 * using a heap over that part.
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

extern void __make_heap__H4ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparatorZ30ClankVehicleHoverAutoAimResultZi_X01X01X11PX21PX31_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResultSortEntryComparator comp, ClankVehicleHoverAutoAimResult *valueType, int *distanceType);
extern void __adjust_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(
    ClankVehicleHoverAutoAimResult *first, int hole, int count, unsigned long value, ClankVehicleHoverAutoAimResultSortEntryComparator comp);
extern void sort_heap__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResultSortEntryComparator comp);

static __inline__ int IsLower(float a, float b)
{
    return a < b;
}

/* The comparator's operator(): targets whose type is 1 come first, then the lower score. */
static __inline__ long Compare(const ClankVehicleHoverAutoAimResult *a, const ClankVehicleHoverAutoAimResult *b)
{
    int aFirst = a->s.target->info->type == 1;
    int bFirst = b->s.target->info->type == 1;

    if (aFirst && !bFirst) {
        return 1;
    } else if (bFirst && !aFirst) {
        return 0;
    }
    return IsLower(a->s.score, b->s.score);
}

/* The entry as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackEntry(ClankVehicleHoverAutoAimResult entry)
{
    return ((unsigned long)entry.word[1] << 32) | entry.word[0];
}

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

void __partial_sort__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X01PX11X21_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *middle, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResult *valueType, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    ClankVehicleHoverAutoAimResult *i;

    __make_heap__H4ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparatorZ30ClankVehicleHoverAutoAimResultZi_X01X01X11PX21PX31_v(first, middle, 0, 0, 0);
    for (i = middle; i < last; i++) {
        if (Compare(i, first)) {
            PopHeapTo(first, middle, i, *i, 0);
        }
    }
    sort_heap__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(first, middle, 0);
}
