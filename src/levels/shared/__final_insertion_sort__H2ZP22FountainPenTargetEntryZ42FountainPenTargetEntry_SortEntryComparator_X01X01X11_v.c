/* __final_insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Final stage of the fountain pen target sort: ranges of up to sixteen entries are
 * insertion sorted in one pass; longer ranges sort their first sixteen entries and
 * then finish the rest with the unguarded insertion sort.
 */
typedef struct FountainPenTargetEntry {
    char pad_00[8];
} FountainPenTargetEntry;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int FountainPenTargetEntry_SortEntryComparator;

extern void __insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(
                       FountainPenTargetEntry *first, FountainPenTargetEntry *last, int comp);
extern void __unguarded_insertion_sort_aux__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01PX11X21_v(
                       FountainPenTargetEntry *first, FountainPenTargetEntry *last, int comp, int extra);

void __final_insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(
                       FountainPenTargetEntry *first, FountainPenTargetEntry *last, FountainPenTargetEntry_SortEntryComparator comp)
{
    if (last - first > 16) {
        FountainPenTargetEntry *middle = first + 16;

        __insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(first, middle, 0);
        __unguarded_insertion_sort_aux__H3ZP22FountainPenTargetEntryZ22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01PX11X21_v(middle, last, 0, 0);
    } else {
        __insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v(first, last, 0);
    }
}
