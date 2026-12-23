/* __adjust_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sifts the hole of a heap of actor pointers down to a leaf, then pushes the
 * given actor up from there.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__adjust_heap__H3ZPUsZiZUs_X01X11X11X21_v.c.
 */

typedef struct BackgroundPersonSimpleActor BackgroundPersonSimpleActor;

typedef unsigned char (BackgroundPersonSimpleActorLess)(BackgroundPersonSimpleActor *a, BackgroundPersonSimpleActor *b);

extern void __push_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(
    BackgroundPersonSimpleActor **first, int hole, int top, BackgroundPersonSimpleActor *value, BackgroundPersonSimpleActorLess *comp);

void __adjust_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(
    BackgroundPersonSimpleActor **first, int hole, int count, BackgroundPersonSimpleActor *value, BackgroundPersonSimpleActorLess *comp)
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
    __push_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(first, hole, top, value, comp);
}
