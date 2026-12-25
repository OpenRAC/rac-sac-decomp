/* __introsort_loop__H4ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZiZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21X31_v -- 836 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Introsort loop over the hover auto-aim results: partitions around the median
 * of three until sixteen or fewer entries are left, or sorts the whole range at
 * once when the depth limit is used up.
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

extern void __partial_sort__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X01PX11X21_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *middle, ClankVehicleHoverAutoAimResult *last,
    ClankVehicleHoverAutoAimResult *type, ClankVehicleHoverAutoAimResultSortEntryComparator comp);

extern ClankVehicleHoverAutoAimResult *__unguarded_partition__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11X21_X01(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, unsigned long pivot,
    ClankVehicleHoverAutoAimResultSortEntryComparator comp);

static __inline__ const ClankVehicleHoverAutoAimResult *Median(const ClankVehicleHoverAutoAimResult *a,
    const ClankVehicleHoverAutoAimResult *b, const ClankVehicleHoverAutoAimResult *c)
{
    if (Compare(a, b)) {
        if (Compare(b, c))
            return b;
        else if (Compare(a, c))
            return c;
        else
            return a;
    } else if (Compare(a, c))
        return a;
    else if (Compare(b, c))
        return c;
    else
        return b;
}

void __introsort_loop__H4ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZiZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21X31_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResult *type,
    int depth, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    while (last - first > 16) {
        ClankVehicleHoverAutoAimResult *cut;

        if (depth == 0) {
            __partial_sort__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X01PX11X21_v(
                first, last, last, 0, 0);
            return;
        }
        --depth;
        cut = __unguarded_partition__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11X21_X01(
            first, last, PackEntry(*Median(first, first + (last - first) / 2, last - 1)), 0);
        __introsort_loop__H4ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZiZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21X31_v(
            cut, last, 0, depth, 0);
        last = cut;
    }
}
