/* __adjust_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sifts the hole of a heap of hover auto-aim results down to a leaf, then
 * pushes the given entry up from there.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__adjust_heap__H3ZPUsZiZUs_X01X11X11X21_v.c.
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

extern void __push_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(
    ClankVehicleHoverAutoAimResult *first, int hole, int top, unsigned long value, ClankVehicleHoverAutoAimResultSortEntryComparator comp);

static __inline__ int IsLower(float a, float b)
{
    return a < b;
}

/* The comparator's operator(): targets whose type is 1 come first, then the lower score. */
static __inline__ unsigned char Compare(const ClankVehicleHoverAutoAimResult *a, const ClankVehicleHoverAutoAimResult *b)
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

void __adjust_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(
    ClankVehicleHoverAutoAimResult *first, int hole, int count, ClankVehicleHoverAutoAimResult value, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    int top = hole;
    int child = hole * 2 + 2;

    while (child < count) {
        if (Compare(&first[child], &first[child - 1])) {
            child--;
        }
        first[hole] = first[child];
        hole = child;
        child = (hole + 1) * 2;
    }
    if (child == count) {
        first[hole] = first[child - 1];
        hole = child - 1;
    }
    __push_heap__H4ZP30ClankVehicleHoverAutoAimResultZiZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X11X21X31_v(first, hole, top, PackEntry(value), 0);
}
