/* __adjust_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sifts the hole down to a leaf of the heap, then pushes the value up from
 * there.
 */

struct Moby;

typedef union FountainPenTargetEntry {
    struct {
        struct Moby *moby;  /* 0x00 */
        float alignment;    /* 0x04 */
    } s;
    unsigned int word[2];
} FountainPenTargetEntry;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int FountainPenTargetEntry_SortEntryComparator;

extern void __push_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(
                       FountainPenTargetEntry *heap, int hole, int top, unsigned long value, FountainPenTargetEntry_SortEntryComparator comp);

typedef struct CompareResult {
    unsigned char value;
} CompareResult;

/* The comparator orders the entries by descending alignment. */
static __inline__ CompareResult SortsBefore(const FountainPenTargetEntry *a, const FountainPenTargetEntry *b)
{
    CompareResult result;

    result.value = a->s.alignment > b->s.alignment;
    return result;
}

/* The entry as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackEntry(FountainPenTargetEntry entry)
{
    return ((unsigned long)entry.word[1] << 32) | entry.word[0];
}

void __adjust_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(FountainPenTargetEntry *heap, int hole, int count, FountainPenTargetEntry value,
                       FountainPenTargetEntry_SortEntryComparator comp)
{
    int top = hole;
    int child = hole * 2 + 2;

    while (child < count) {
        if (SortsBefore(&heap[child], &heap[child - 1]).value) {
            child--;
        }
        heap[hole] = heap[child];
        hole = child;
        child = (hole + 1) * 2;
    }
    if (child == count) {
        heap[hole] = heap[child - 1];
        hole = child - 1;
    }
    __push_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(heap, hole, top, PackEntry(value), 0);
}
