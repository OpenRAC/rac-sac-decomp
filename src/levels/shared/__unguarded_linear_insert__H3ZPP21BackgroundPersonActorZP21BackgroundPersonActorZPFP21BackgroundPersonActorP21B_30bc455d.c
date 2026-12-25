/* __unguarded_linear_insert__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X21_v -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shifts earlier pointers up while the value sorts before them, then stores the
 * value.
 */

typedef struct BackgroundPersonActor BackgroundPersonActor;
typedef unsigned char (*BackgroundPersonCompare)(BackgroundPersonActor *, BackgroundPersonActor *);

void __unguarded_linear_insert__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X21_v(BackgroundPersonActor **place, BackgroundPersonActor *value, BackgroundPersonCompare comp)
{
    BackgroundPersonActor **prev = place - 1;

    while (comp(value, *prev)) {
        place[0] = prev[0];
        place = prev;
        prev = place - 1;
    }
    *place = value;
}
