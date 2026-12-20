/* __final_insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Final stage of the hover auto-aim result sort: ranges of up to sixteen entries are
 * insertion sorted in one pass; longer ranges sort their first sixteen entries and
 * then finish the rest with the unguarded insertion sort.
 */
typedef struct ClankVehicleHoverAutoAimResult {
    char pad_00[8];
} ClankVehicleHoverAutoAimResult;

/* Empty comparator object of the mangled signature: nothing is read from it. */
typedef int ClankVehicleHoverAutoAimResultSortEntryComparator;

extern void __insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(
                       ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, int comp);
extern void __unguarded_insertion_sort_aux__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21_v(
                       ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, int comp, int extra);

void __final_insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(
                       ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResultSortEntryComparator comp)
{
    if (last - first > 16) {
        ClankVehicleHoverAutoAimResult *middle = first + 16;

        __insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(first, middle, 0);
        __unguarded_insertion_sort_aux__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21_v(middle, last, 0, 0);
    } else {
        __insertion_sort__H2ZP30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01X11_v(first, last, 0);
    }
}
