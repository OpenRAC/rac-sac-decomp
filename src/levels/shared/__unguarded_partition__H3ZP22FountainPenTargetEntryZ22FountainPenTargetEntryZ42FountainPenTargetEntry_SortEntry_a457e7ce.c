/* __unguarded_partition__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11X21_X01 -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits the range around the pivot and returns the start of the second part.
 */

struct Moby;

typedef struct FountainPenTargetEntry {
    struct Moby *moby;  /* 0x00 */
    float alignment;    /* 0x04 */
} FountainPenTargetEntry;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int FountainPenTargetEntry_SortEntryComparator;

typedef struct CompareResult {
    unsigned char value;
} CompareResult;

/* The comparator orders the entries by descending alignment. */
static __inline__ CompareResult SortsBefore(const FountainPenTargetEntry *a, const FountainPenTargetEntry *b)
{
    CompareResult result;

    result.value = a->alignment > b->alignment;
    return result;
}

FountainPenTargetEntry *__unguarded_partition__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11X21_X01(FountainPenTargetEntry *first, FountainPenTargetEntry *last,
                       FountainPenTargetEntry pivot, FountainPenTargetEntry_SortEntryComparator comp)
{
    while (1) {
        FountainPenTargetEntry saved;

        while (SortsBefore(first, &pivot).value) {
            ++first;
        }
        --last;
        while (SortsBefore(&pivot, last).value) {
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
