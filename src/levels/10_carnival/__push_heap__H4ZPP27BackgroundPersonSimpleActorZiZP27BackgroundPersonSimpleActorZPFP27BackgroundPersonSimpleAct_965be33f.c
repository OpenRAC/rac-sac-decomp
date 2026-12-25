/* __push_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the hole towards the root of the heap while the parent sorts before
 * the value, then stores the value in it.
 */

typedef struct BackgroundPersonSimpleActor BackgroundPersonSimpleActor;
typedef unsigned char (*BackgroundPersonCompare)(BackgroundPersonSimpleActor *, BackgroundPersonSimpleActor *);

void __push_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(BackgroundPersonSimpleActor **heap, int hole, int top, BackgroundPersonSimpleActor *value, BackgroundPersonCompare comp)
{
    int parent = (hole - 1) / 2;

    while (hole > top && comp(heap[parent], value)) {
        heap[hole] = heap[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    heap[hole] = value;
}
