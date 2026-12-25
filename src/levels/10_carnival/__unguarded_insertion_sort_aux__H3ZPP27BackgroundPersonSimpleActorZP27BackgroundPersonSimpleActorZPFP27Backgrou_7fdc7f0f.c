/* __unguarded_insertion_sort_aux__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21_v -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inserts every pointer of the range into the sorted pointers before it.
 */

typedef struct BackgroundPersonSimpleActor BackgroundPersonSimpleActor;
typedef unsigned char (*BackgroundPersonCompare)(BackgroundPersonSimpleActor *, BackgroundPersonSimpleActor *);

extern void __unguarded_linear_insert__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X21_v(BackgroundPersonSimpleActor **place, BackgroundPersonSimpleActor *value, BackgroundPersonCompare comp);

void __unguarded_insertion_sort_aux__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21_v(BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **last, BackgroundPersonSimpleActor **type, BackgroundPersonCompare comp)
{
    BackgroundPersonSimpleActor **place;

    for (place = first; place != last; ++place) {
        __unguarded_linear_insert__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X21_v(place, *place, comp);
    }
}
