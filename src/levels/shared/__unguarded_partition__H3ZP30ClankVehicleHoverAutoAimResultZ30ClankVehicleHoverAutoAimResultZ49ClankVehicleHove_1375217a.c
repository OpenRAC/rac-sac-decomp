/* __unguarded_partition__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11X21_X01 -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits a range of hover auto-aim results around the pivot entry and returns
 * the start of the second part.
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

ClankVehicleHoverAutoAimResult *__unguarded_partition__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11X21_X01(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResult pivot, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    while (1) {
        ClankVehicleHoverAutoAimResult saved;

        while (Compare(first, &pivot)) {
            ++first;
        }
        --last;
        while (Compare(&pivot, last)) {
            --last;
        }
        if (!(first < last)) {
            return first;
        }
        saved = *first;
        *first = *last;
        *last = saved;
        ++first;
    }
}
