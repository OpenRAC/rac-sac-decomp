/* __partial_sort__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X01PX11X21_v -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the best fountain pen targets of a range into its first part: a heap of
 * that part takes in every later entry that sorts before its top.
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

extern void __make_heap__H4ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparatorZ22FountainPenTargetEntryZi_X01X01X11PX21PX31_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry_SortEntryComparator comp, FountainPenTargetEntry *valueType, int *distanceType);

extern void sort_heap__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry_SortEntryComparator comp);

extern void __adjust_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(
    FountainPenTargetEntry *heap, int hole, int count, unsigned long value, FountainPenTargetEntry_SortEntryComparator comp);

/* The entry as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackEntry(FountainPenTargetEntry entry)
{
    return ((unsigned long)entry.word[1] << 32) | entry.word[0];
}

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

/* The entry an iterator refers to. */
static __inline__ FountainPenTargetEntry *Entry(FountainPenTargetEntry *const *it)
{
    return *it;
}

static __inline__ void PopHeapTo(FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry *result, FountainPenTargetEntry value)
{
    *result = *first;
    __adjust_heap__H4ZP22FountainPenTargetEntryZiZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X11X21X31_v(first, 0, last - first, PackEntry(value), 0);
}

void __partial_sort__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X01PX11X21_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *middle, FountainPenTargetEntry *last, FountainPenTargetEntry *valueType, FountainPenTargetEntry_SortEntryComparator comp)
{
    FountainPenTargetEntry *i;

    __make_heap__H4ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparatorZ22FountainPenTargetEntryZi_X01X01X11PX21PX31_v(first, middle, 0, 0, 0);
    for (i = middle; i < last; i++) {
        if (SortsBefore(i, Entry(&first)).value) {
            PopHeapTo(first, middle, i, *i);
        }
    }
    sort_heap__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(first, middle, 0);
}
