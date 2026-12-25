/* sort_heap__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts a heap of fountain pen targets in place: moves the top entry behind the
 * shrinking heap and sifts the displaced entry down from the root.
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

extern void __adjust_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(
    FountainPenTargetEntry *heap, int hole, int count, unsigned long value, FountainPenTargetEntry_SortEntryComparator comp);

/* The entry as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackEntry(FountainPenTargetEntry entry)
{
    return ((unsigned long)entry.word[1] << 32) | entry.word[0];
}

/* The entry an iterator refers to. */
static __inline__ FountainPenTargetEntry *Entry(FountainPenTargetEntry *const *it)
{
    return *it;
}

static __inline__ void PopHeapTo(FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry *result, FountainPenTargetEntry value)
{
    *result = *Entry(&first);
    __adjust_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(first, 0, last - first, PackEntry(value), 0);
}

static __inline__ void PopHeap(FountainPenTargetEntry *first, FountainPenTargetEntry *last)
{
    PopHeapTo(first, last - 1, last - 1, *(last - 1));
}

void sort_heap__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry_SortEntryComparator comp)
{
    while (last - first > 1) {
        PopHeap(first, last--);
    }
}
