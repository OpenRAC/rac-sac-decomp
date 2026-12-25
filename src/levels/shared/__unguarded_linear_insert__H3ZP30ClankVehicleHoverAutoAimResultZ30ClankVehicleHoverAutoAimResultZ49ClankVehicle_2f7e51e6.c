/* __unguarded_linear_insert__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X21_v -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shifts earlier results up while the value sorts before them, then stores the
 * value. Targets of kind 1 come first, then the smaller score.
 */

typedef struct AutoAimTargetInfo {
    char pad_00[0x4B];
    unsigned char kind; /* 0x4B */
} AutoAimTargetInfo;

typedef struct AutoAimTarget {
    char pad_00[0x40];
    AutoAimTargetInfo *info; /* 0x40 */
} AutoAimTarget;

typedef struct ClankVehicleHoverAutoAimResult {
    AutoAimTarget *target; /* 0x00 */
    float score;           /* 0x04 */
} ClankVehicleHoverAutoAimResult;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int ClankVehicleHoverAutoAimResultSortEntryComparator;

static __inline__ int IsLower(float a, float b)
{
    return a < b;
}

/* The comparator's operator(): targets of kind 1 come first, then the lower score. The answer is a register-wide truth value. */
static __inline__ long SortsBefore(const ClankVehicleHoverAutoAimResult *a, const ClankVehicleHoverAutoAimResult *b)
{
    int aFirst = a->target->info->kind == 1;
    int bFirst = b->target->info->kind == 1;

    if (aFirst && !bFirst) {
        return 1;
    }
    if (bFirst && !aFirst) {
        return 0;
    }
    return IsLower(a->score, b->score);
}

void __unguarded_linear_insert__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X21_v(ClankVehicleHoverAutoAimResult *place, ClankVehicleHoverAutoAimResult value,
                       ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    ClankVehicleHoverAutoAimResult *prev = place - 1;

    while (SortsBefore(&value, prev)) {
        place[0] = prev[0];
        place = prev;
        prev = place - 1;
    }
    *place = value;
}
