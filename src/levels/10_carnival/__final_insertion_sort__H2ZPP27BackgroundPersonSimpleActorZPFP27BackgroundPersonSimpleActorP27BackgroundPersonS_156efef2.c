/* __final_insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Final stage of the background person simple actor sort: ranges of up to
 * sixteen pointers are insertion sorted in one pass; longer ranges sort their
 * first sixteen pointers and then finish the rest with the unguarded insertion sort.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__final_insertion_sort__H2ZP22FountainPenTargetEntryZ42FountainPenTargetEntry_SortEntryComparator_X01X01X11_v.c.
 */
typedef struct BackgroundPersonSimpleActor BackgroundPersonSimpleActor;

extern void __insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(
                       BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **last, int comp);
extern void __unguarded_insertion_sort_aux__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21_v(
                       BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **last, int zero, int comp);

void __final_insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(
                       BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **last, int comp)
{
    if (last - first > 16) {
        BackgroundPersonSimpleActor **middle = first + 16;

        __insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(first, middle, comp);
        __unguarded_insertion_sort_aux__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21_v(middle, last, 0, comp);
    } else {
        __insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(first, last, comp);
    }
}
