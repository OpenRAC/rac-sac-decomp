/* __partial_sort__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X01PX11X21_v -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the smallest pointers of the range into its first part: a heap of that
 * part takes in every later pointer that sorts before its top.
 * The type tags are null pointers, and nothing reads the one passed to PopHeap.
 */

typedef struct BackgroundPersonActor BackgroundPersonActor;
typedef unsigned char (*BackgroundPersonCompare)(BackgroundPersonActor *, BackgroundPersonActor *);

extern void __make_heap__H4ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_bZP21BackgroundPersonActorZi_X01X01X11PX21PX31_v(BackgroundPersonActor **heap, BackgroundPersonActor **end, BackgroundPersonCompare comp, BackgroundPersonActor **type, int *distance);
extern void __adjust_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(BackgroundPersonActor **heap, int hole, int count, BackgroundPersonActor *value, BackgroundPersonCompare comp);
extern void sort_heap__H2ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X11_v(BackgroundPersonActor **heap, BackgroundPersonActor **end, BackgroundPersonCompare comp);

/* The type tag of the distances between two pointers. */
static __inline__ int *DistanceType(BackgroundPersonActor **const *position)
{
    return 0;
}

/* Moves the top of the heap to the result slot and puts the value in its place. */
static __inline__ void PopHeap(BackgroundPersonActor **heap, BackgroundPersonActor **end, BackgroundPersonActor **result, BackgroundPersonActor *value, BackgroundPersonCompare comp, int *distance)
{
    *result = *heap;
    __adjust_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(heap, 0, end - heap, value, comp);
}

void __partial_sort__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X01PX11X21_v(BackgroundPersonActor **first, BackgroundPersonActor **middle, BackgroundPersonActor **last, BackgroundPersonActor **type, BackgroundPersonCompare comp)
{
    BackgroundPersonActor **slot;

    __make_heap__H4ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_bZP21BackgroundPersonActorZi_X01X01X11PX21PX31_v(first, middle, comp, 0, 0);
    for (slot = middle; slot < last; ++slot) {
        if (comp(*slot, *first)) {
            PopHeap(first, middle, slot, *slot, comp, DistanceType(&first));
        }
    }
    sort_heap__H2ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X11_v(first, middle, comp);
}
