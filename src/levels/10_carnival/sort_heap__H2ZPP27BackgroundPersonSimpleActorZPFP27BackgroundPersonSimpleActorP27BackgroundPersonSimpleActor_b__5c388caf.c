/* sort_heap__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts a max heap of actor pointers in place: moves the largest one behind the
 * shrinking heap and sifts the displaced one down from the root.
 */

struct BackgroundPersonSimpleActor;
typedef unsigned char (*BackgroundPersonSimpleCompare)(struct BackgroundPersonSimpleActor *, struct BackgroundPersonSimpleActor *);

extern void __adjust_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(struct BackgroundPersonSimpleActor **heap, int hole, int count, struct BackgroundPersonSimpleActor *value, BackgroundPersonSimpleCompare comp);

/* The two type tags of the iterator, passed on as null pointers. */
static __inline__ struct BackgroundPersonSimpleActor **ValueType(struct BackgroundPersonSimpleActor **const *iterator)
{
    return 0;
}

static __inline__ int *DistanceType(struct BackgroundPersonSimpleActor **const *iterator)
{
    return 0;
}

static __inline__ void PopHeapTo(struct BackgroundPersonSimpleActor **first, struct BackgroundPersonSimpleActor **last, struct BackgroundPersonSimpleActor **result, struct BackgroundPersonSimpleActor *value, BackgroundPersonSimpleCompare comp, int *distanceType)
{
    *result = *first;
    __adjust_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(first, 0, last - first, value, comp);
}

static __inline__ void PopHeapAux(struct BackgroundPersonSimpleActor **first, struct BackgroundPersonSimpleActor **last, struct BackgroundPersonSimpleActor **valueType, BackgroundPersonSimpleCompare comp)
{
    PopHeapTo(first, last - 1, last - 1, *(last - 1), comp, DistanceType(&first));
}

static __inline__ void PopHeap(struct BackgroundPersonSimpleActor **first, struct BackgroundPersonSimpleActor **last, BackgroundPersonSimpleCompare comp)
{
    PopHeapAux(first, last, ValueType(&first), comp);
}

void sort_heap__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(struct BackgroundPersonSimpleActor **first, struct BackgroundPersonSimpleActor **last, BackgroundPersonSimpleCompare comp)
{
    while (last - first > 1) {
        PopHeap(first, last--, comp);
    }
}
