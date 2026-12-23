/* __introsort_loop__H4ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZiZ42FountainPenTargetEntry_SortEntryComparator_X01X01PX11X21X31_v -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Introsort loop over the fountain pen target entries, ordered by their
 * score: partitions around the median of three until sixteen or fewer entries
 * are left, or sorts the whole range at once when the depth limit is used up.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__introsort_loop__H3ZPUsZUsZi_X01X01PX11X21_v.c.
 */

typedef union FountainPenTargetEntry {
    struct {
        void *target;           /* 0x00 */
        float score;            /* 0x04 */
    } s;
    unsigned int word[2];
} FountainPenTargetEntry;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int FountainPenTargetEntry_SortEntryComparator;

extern void __partial_sort__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X01PX11X21_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *middle, FountainPenTargetEntry *last,
    FountainPenTargetEntry *type, FountainPenTargetEntry_SortEntryComparator comp);
extern FountainPenTargetEntry *__unguarded_partition__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11X21_X01(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, unsigned long pivot,
    FountainPenTargetEntry_SortEntryComparator comp);

/* The bool result of the comparator. */
typedef struct SortResult {
    unsigned char value;
} SortResult;

/* Larger scores come first. */
static __inline__ SortResult Compare(const FountainPenTargetEntry *a, const FountainPenTargetEntry *b)
{
    SortResult result;

    result.value = b->s.score < a->s.score;
    return result;
}

#define Before(a, b) (Compare(a, b).value)

static __inline__ const FountainPenTargetEntry *Median(const FountainPenTargetEntry *a,
    const FountainPenTargetEntry *b, const FountainPenTargetEntry *c)
{
    if (Before(a, b)) {
        if (Before(b, c))
            return b;
        else if (Before(a, c))
            return c;
        else
            return a;
    } else if (Before(a, c))
        return a;
    else if (Before(b, c))
        return c;
    else
        return b;
}

/* The entry as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackEntry(FountainPenTargetEntry entry)
{
    return ((unsigned long)entry.word[1] << 32) | entry.word[0];
}

void __introsort_loop__H4ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZiZ42FountainPenTargetEntry_SortEntryComparator_X01X01PX11X21X31_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry *type,
    int depth, FountainPenTargetEntry_SortEntryComparator comp)
{
    while (last - first > 16) {
        FountainPenTargetEntry *cut;

        if (depth == 0) {
            __partial_sort__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X01PX11X21_v(
                first, last, last, 0, 0);
            return;
        }
        --depth;
        cut = __unguarded_partition__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11X21_X01(
            first, last, PackEntry(*Median(first, first + (last - first) / 2, last - 1)), 0);
        __introsort_loop__H4ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZiZ42FountainPenTargetEntry_SortEntryComparator_X01X01PX11X21X31_v(
            cut, last, 0, depth, 0);
        last = cut;
    }
}
