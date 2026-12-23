/* __adjust_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sifts the hole of a heap of actor pointers down to a leaf, then pushes the
 * given actor up from there.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__adjust_heap__H3ZPUsZiZUs_X01X11X11X21_v.c.
 */

typedef struct BackgroundPersonActor BackgroundPersonActor;

typedef unsigned char (BackgroundPersonActorLess)(BackgroundPersonActor *a, BackgroundPersonActor *b);

extern void __push_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(
    BackgroundPersonActor **first, int hole, int top, BackgroundPersonActor *value, BackgroundPersonActorLess *comp);

void __adjust_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(
    BackgroundPersonActor **first, int hole, int count, BackgroundPersonActor *value, BackgroundPersonActorLess *comp)
{
    int top = hole;
    int child = hole * 2 + 2;

    while (child < count) {
        if (comp(first[child], first[child - 1])) {
            child--;
        }
        first[hole] = first[child];
        hole = child;
        child = (hole + 1) * 2;
    }
    if (child == count) {
        first[hole] = first[child - 1];
        hole = child - 1;
    }
    __push_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(first, hole, top, value, comp);
}
