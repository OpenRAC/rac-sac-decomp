/* __push_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the hole towards the root of the heap while the parent sorts before
 * the value, then stores the value in it.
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

void __push_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(FountainPenTargetEntry *heap, int hole, int top, FountainPenTargetEntry value,
                       FountainPenTargetEntry_SortEntryComparator comp)
{
    int parent = (hole - 1) / 2;

    while (hole > top && SortsBefore(&heap[parent], &value).value) {
        heap[hole] = heap[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    heap[hole] = value;
}
