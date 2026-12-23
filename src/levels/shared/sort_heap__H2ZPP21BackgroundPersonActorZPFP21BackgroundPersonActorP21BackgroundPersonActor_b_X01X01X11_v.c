/* sort_heap__H2ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X11_v -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts a max heap of actor pointers in place: moves the largest one behind the
 * shrinking heap and sifts the displaced one down from the root.
 */

struct BackgroundPersonActor;
typedef unsigned char (*BackgroundPersonCompare)(struct BackgroundPersonActor *, struct BackgroundPersonActor *);

extern void __adjust_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(struct BackgroundPersonActor **heap, int hole, int count, struct BackgroundPersonActor *value, BackgroundPersonCompare comp);

/* The two type tags of the iterator, passed on as null pointers. */
static __inline__ struct BackgroundPersonActor **ValueType(struct BackgroundPersonActor **const *iterator)
{
    return 0;
}

static __inline__ int *DistanceType(struct BackgroundPersonActor **const *iterator)
{
    return 0;
}

static __inline__ void PopHeapTo(struct BackgroundPersonActor **first, struct BackgroundPersonActor **last, struct BackgroundPersonActor **result, struct BackgroundPersonActor *value, BackgroundPersonCompare comp, int *distanceType)
{
    *result = *first;
    __adjust_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(first, 0, last - first, value, comp);
}

static __inline__ void PopHeapAux(struct BackgroundPersonActor **first, struct BackgroundPersonActor **last, struct BackgroundPersonActor **valueType, BackgroundPersonCompare comp)
{
    PopHeapTo(first, last - 1, last - 1, *(last - 1), comp, DistanceType(&first));
}

static __inline__ void PopHeap(struct BackgroundPersonActor **first, struct BackgroundPersonActor **last, BackgroundPersonCompare comp)
{
    PopHeapAux(first, last, ValueType(&first), comp);
}

void sort_heap__H2ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X11_v(struct BackgroundPersonActor **first, struct BackgroundPersonActor **last, BackgroundPersonCompare comp)
{
    while (last - first > 1) {
        PopHeap(first, last--, comp);
    }
}
