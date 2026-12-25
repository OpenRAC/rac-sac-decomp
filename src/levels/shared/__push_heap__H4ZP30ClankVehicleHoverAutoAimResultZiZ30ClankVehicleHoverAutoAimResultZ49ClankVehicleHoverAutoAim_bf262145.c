/* __push_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the hole of a heap of hover auto-aim results towards the root while the
 * parent sorts before the value, then stores the value in it.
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

void __push_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(ClankVehicleHoverAutoAimResult *first, int hole, int top, ClankVehicleHoverAutoAimResult value, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    int parent = (hole - 1) / 2;

    while (hole > top && Compare(&first[parent], &value)) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = value;
}
