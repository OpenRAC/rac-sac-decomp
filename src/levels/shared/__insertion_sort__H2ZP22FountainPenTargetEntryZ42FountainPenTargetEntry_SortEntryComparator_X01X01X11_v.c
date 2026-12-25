/* __insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Insertion sort of fountain pen targets: an entry that sorts before the first one
 * moves the sorted part up by one place and goes to the front, any other entry is
 * placed by the unguarded linear insert.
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

extern void __unguarded_linear_insert__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X21_v(
    FountainPenTargetEntry *last, unsigned long value, FountainPenTargetEntry_SortEntryComparator comp);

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

static __inline__ FountainPenTargetEntry *CopyBackward(FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry *result)
{
    int n;

    for (n = last - first; n > 0; n--) {
        *--result = *--last;
    }
    return result;
}

/* Places the entry at last into the sorted range before it. */
static __inline__ void LinearInsert(FountainPenTargetEntry *first, FountainPenTargetEntry *last)
{
    FountainPenTargetEntry value = *last;

    if (SortsBefore(&value, first).value) {
        CopyBackward(first, last, last + 1);
        *first = value;
    } else {
        __unguarded_linear_insert__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X11X21_v(last, PackEntry(value), 0);
    }
}

void __insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(
    FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry_SortEntryComparator comp)
{
    FountainPenTargetEntry *i;

    if (first == last) {
        return;
    }
    for (i = first + 1; i != last; i++) {
        LinearInsert(Entry(&first), i);
    }
}
