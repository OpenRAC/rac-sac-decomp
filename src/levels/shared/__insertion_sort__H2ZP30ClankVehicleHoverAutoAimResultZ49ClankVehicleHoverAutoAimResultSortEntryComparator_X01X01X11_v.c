/* __insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Insertion sort of a range of hover auto-aim results: an entry that belongs
 * before the first one moves the sorted part up, any other is inserted from
 * the back.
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

extern void __unguarded_linear_insert__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X21_v(
    ClankVehicleHoverAutoAimResult *last, unsigned long value, ClankVehicleHoverAutoAimResultSortEntryComparator comp);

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

static __inline__ ClankVehicleHoverAutoAimResult *CopyBackward(ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResult *result)
{
    int n;

    for (n = last - first; n > 0; n--) {
        *--result = *--last;
    }
    return result;
}

/* The entry an iterator refers to. */
static __inline__ ClankVehicleHoverAutoAimResult *Entry(ClankVehicleHoverAutoAimResult *const *it)
{
    return *it;
}

static __inline__ void LinearInsert(ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResult value, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    if (Compare(&value, first)) {
        CopyBackward(first, last, last + 1);
        *first = value;
    } else {
        __unguarded_linear_insert__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X21_v(last, PackEntry(value), comp);
    }
}

void __insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    ClankVehicleHoverAutoAimResult *i;

    if (first == last) {
        return;
    }
    for (i = first + 1; i != last; i++) {
        LinearInsert(Entry(&first), i, *i, 0);
    }
}
