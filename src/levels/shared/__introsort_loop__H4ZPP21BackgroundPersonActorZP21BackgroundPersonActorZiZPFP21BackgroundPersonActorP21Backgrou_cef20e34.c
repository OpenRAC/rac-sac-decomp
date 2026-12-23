/* __introsort_loop__H4ZPP21BackgroundPersonActorZP21BackgroundPersonActorZiZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01PX11X21X31_v -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Introsort loop over an array of actor pointers with a comparison callback:
 * partitions around the median of three and falls back to a heap sort when the
 * depth limit is used up.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__introsort_loop__H3ZPUsZUsZi_X01X01PX11X21_v.c.
 */

typedef struct BackgroundPersonActor BackgroundPersonActor;
typedef int (*Compare)(BackgroundPersonActor *a, BackgroundPersonActor *b);

extern void __partial_sort__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X01PX11X21_v(
    BackgroundPersonActor **first, BackgroundPersonActor **middle, BackgroundPersonActor **last,
    BackgroundPersonActor **unused, Compare compare);
extern BackgroundPersonActor **__unguarded_partition__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X11X21_X01(
    BackgroundPersonActor **first, BackgroundPersonActor **last, BackgroundPersonActor *pivot,
    Compare compare);

static __inline__ BackgroundPersonActor **Median(BackgroundPersonActor **a, BackgroundPersonActor **b,
    BackgroundPersonActor **c, Compare compare)
{
    if (compare(*a, *b)) {
        if (compare(*b, *c)) {
            return b;
        } else if (compare(*a, *c)) {
            return c;
        } else {
            return a;
        }
    } else if (compare(*a, *c)) {
        return a;
    } else if (compare(*b, *c)) {
        return c;
    } else {
        return b;
    }
}

void __introsort_loop__H4ZPP21BackgroundPersonActorZP21BackgroundPersonActorZiZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01PX11X21X31_v(
    BackgroundPersonActor **first, BackgroundPersonActor **last, BackgroundPersonActor **unused,
    int depth, Compare compare)
{
    BackgroundPersonActor **cut;

    while (last - first > 16) {
        if (depth == 0) {
            __partial_sort__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X01PX11X21_v(
                first, last, last, 0, compare);
            return;
        }
        --depth;
        cut = __unguarded_partition__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X11X21_X01(
            first, last, *Median(first, first + (last - first) / 2, last - 1, compare), compare);
        __introsort_loop__H4ZPP21BackgroundPersonActorZP21BackgroundPersonActorZiZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01PX11X21X31_v(
            cut, last, 0, depth, compare);
        last = cut;
    }
}
