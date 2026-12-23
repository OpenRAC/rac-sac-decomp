/* __introsort_loop__H4ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZiZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21X31_v -- 340 bytes.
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

typedef struct BackgroundPersonSimpleActor BackgroundPersonSimpleActor;
typedef int (*Compare)(BackgroundPersonSimpleActor *a, BackgroundPersonSimpleActor *b);

extern void __partial_sort__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X01PX11X21_v(
    BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **middle, BackgroundPersonSimpleActor **last,
    BackgroundPersonSimpleActor **unused, Compare compare);
extern BackgroundPersonSimpleActor **__unguarded_partition__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11X21_X01(
    BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **last, BackgroundPersonSimpleActor *pivot,
    Compare compare);

static __inline__ BackgroundPersonSimpleActor **Median(BackgroundPersonSimpleActor **a, BackgroundPersonSimpleActor **b,
    BackgroundPersonSimpleActor **c, Compare compare)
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

void __introsort_loop__H4ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZiZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21X31_v(
    BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **last, BackgroundPersonSimpleActor **unused,
    int depth, Compare compare)
{
    BackgroundPersonSimpleActor **cut;

    while (last - first > 16) {
        if (depth == 0) {
            __partial_sort__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X01PX11X21_v(
                first, last, last, 0, compare);
            return;
        }
        --depth;
        cut = __unguarded_partition__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11X21_X01(
            first, last, *Median(first, first + (last - first) / 2, last - 1, compare), compare);
        __introsort_loop__H4ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZiZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21X31_v(
            cut, last, 0, depth, compare);
        last = cut;
    }
}
