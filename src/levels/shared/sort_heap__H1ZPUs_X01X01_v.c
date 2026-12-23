/* sort_heap__H1ZPUs_X01X01_v -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts a max heap in place: moves the largest value behind the shrinking heap
 * and sifts the displaced value down from the root.
 */

extern void __adjust_heap__H3ZPUsZiZUs_X01X11X11X21_v(unsigned short *heap, int hole, int count, unsigned short value);

/* The two type tags of the iterator, passed on as null pointers. */
static __inline__ unsigned short *ValueType(unsigned short *const *iterator)
{
    return 0;
}

static __inline__ int *DistanceType(unsigned short *const *iterator)
{
    return 0;
}

static __inline__ void PopHeapTo(unsigned short *first, unsigned short *last, unsigned short *result, unsigned short value, int *distanceType)
{
    *result = *first;
    __adjust_heap__H3ZPUsZiZUs_X01X11X11X21_v(first, 0, last - first, value);
}

static __inline__ void PopHeapAux(unsigned short *first, unsigned short *last, unsigned short *valueType)
{
    PopHeapTo(first, last - 1, last - 1, *(last - 1), DistanceType(&first));
}

static __inline__ void PopHeap(unsigned short *first, unsigned short *last)
{
    PopHeapAux(first, last, ValueType(&first));
}

void sort_heap__H1ZPUs_X01X01_v(unsigned short *first, unsigned short *last)
{
    while (last - first > 1) {
        PopHeap(first, last--);
    }
}
