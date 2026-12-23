/* __unguarded_insertion_sort_aux__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21_v -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Insertion sort pass over a range whose smallest entry is already in front:
 * each entry is inserted into the sorted part before it. The comparator has no
 * state and is passed as 0.
 */

typedef struct ClankVehicleHoverAutoAimResult {
    int unk_00;     /* 0x00 */
    int unk_04;     /* 0x04 */
} ClankVehicleHoverAutoAimResult;

extern void __unguarded_linear_insert__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X21_v(
    ClankVehicleHoverAutoAimResult *last, long long value, int comp);

/* An entry passed by value travels as one 64-bit argument. */
static __inline__ long long PackEntry(ClankVehicleHoverAutoAimResult entry)
{
    return ((long long)entry.unk_04 << 32) | (unsigned int)entry.unk_00;
}

void __unguarded_insertion_sort_aux__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X01PX11X21_v(
    ClankVehicleHoverAutoAimResult *first, ClankVehicleHoverAutoAimResult *last, ClankVehicleHoverAutoAimResult *type, int comp)
{
    ClankVehicleHoverAutoAimResult *i;

    for (i = first; i != last; i++) {
        __unguarded_linear_insert__H3ZP30ClankVehicleHoverAutoAimResultZ30ClankVehicleHoverAutoAimResultZ49ClankVehicleHoverAutoAimResultSortEntryComparator_X01X11X21_v(i, PackEntry(*i), 0);
    }
}
