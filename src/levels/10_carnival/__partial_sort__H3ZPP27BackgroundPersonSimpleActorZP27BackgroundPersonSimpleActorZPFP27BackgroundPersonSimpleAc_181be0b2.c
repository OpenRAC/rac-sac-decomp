/* __partial_sort__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X01PX11X21_v -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the smallest pointers of the range into its first part: a heap of that
 * part takes in every later pointer that sorts before its top.
 * The type tags are null pointers, and nothing reads the one passed to PopHeap.
 */

typedef struct BackgroundPersonSimpleActor BackgroundPersonSimpleActor;
typedef unsigned char (*BackgroundPersonCompare)(BackgroundPersonSimpleActor *, BackgroundPersonSimpleActor *);

extern void __make_heap__H4ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_bZP27BackgroundPersonSimpleActorZi_X01X01X11PX21PX31_v(BackgroundPersonSimpleActor **heap, BackgroundPersonSimpleActor **end, BackgroundPersonCompare comp, BackgroundPersonSimpleActor **type, int *distance);
extern void __adjust_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(BackgroundPersonSimpleActor **heap, int hole, int count, BackgroundPersonSimpleActor *value, BackgroundPersonCompare comp);
extern void sort_heap__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(BackgroundPersonSimpleActor **heap, BackgroundPersonSimpleActor **end, BackgroundPersonCompare comp);

/* The type tag of the distances between two pointers. */
static __inline__ int *DistanceType(BackgroundPersonSimpleActor **const *position)
{
    return 0;
}

/* Moves the top of the heap to the result slot and puts the value in its place. */
static __inline__ void PopHeap(BackgroundPersonSimpleActor **heap, BackgroundPersonSimpleActor **end, BackgroundPersonSimpleActor **result, BackgroundPersonSimpleActor *value, BackgroundPersonCompare comp, int *distance)
{
    *result = *heap;
    __adjust_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(heap, 0, end - heap, value, comp);
}

void __partial_sort__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X01PX11X21_v(BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **middle, BackgroundPersonSimpleActor **last, BackgroundPersonSimpleActor **type, BackgroundPersonCompare comp)
{
    BackgroundPersonSimpleActor **slot;

    __make_heap__H4ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_bZP27BackgroundPersonSimpleActorZi_X01X01X11PX21PX31_v(first, middle, comp, 0, 0);
    for (slot = middle; slot < last; ++slot) {
        if (comp(*slot, *first)) {
            PopHeap(first, middle, slot, *slot, comp, DistanceType(&first));
        }
    }
    sort_heap__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(first, middle, comp);
}
