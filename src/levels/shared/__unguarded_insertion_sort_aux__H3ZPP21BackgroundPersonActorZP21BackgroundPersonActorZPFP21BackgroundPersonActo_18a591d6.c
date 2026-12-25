/* __unguarded_insertion_sort_aux__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01PX11X21_v -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inserts every pointer of the range into the sorted pointers before it.
 */

typedef struct BackgroundPersonActor BackgroundPersonActor;
typedef unsigned char (*BackgroundPersonCompare)(BackgroundPersonActor *, BackgroundPersonActor *);

extern void __unguarded_linear_insert__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X21_v(BackgroundPersonActor **place, BackgroundPersonActor *value, BackgroundPersonCompare comp);

void __unguarded_insertion_sort_aux__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01PX11X21_v(BackgroundPersonActor **first, BackgroundPersonActor **last, BackgroundPersonActor **type, BackgroundPersonCompare comp)
{
    BackgroundPersonActor **place;

    for (place = first; place != last; ++place) {
        __unguarded_linear_insert__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X21_v(place, *place, comp);
    }
}
