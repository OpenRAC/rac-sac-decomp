/* __unguarded_linear_insert__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X21_v -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shifts earlier entries up while the value sorts before them, then stores the
 * value.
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

void __unguarded_linear_insert__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X21_v(FountainPenTargetEntry *place, FountainPenTargetEntry value,
                       FountainPenTargetEntry_SortEntryComparator comp)
{
    FountainPenTargetEntry *prev = place - 1;

    while (SortsBefore(&value, prev).value) {
        place[0] = prev[0];
        place = prev;
        prev = place - 1;
    }
    *place = value;
}
