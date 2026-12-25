/* __push_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the hole towards the root of the heap while the parent sorts before
 * the value, then stores the value in it.
 */

typedef struct BackgroundPersonActor BackgroundPersonActor;
typedef unsigned char (*BackgroundPersonCompare)(BackgroundPersonActor *, BackgroundPersonActor *);

void __push_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(BackgroundPersonActor **heap, int hole, int top, BackgroundPersonActor *value, BackgroundPersonCompare comp)
{
    int parent = (hole - 1) / 2;

    while (hole > top && comp(heap[parent], value)) {
        heap[hole] = heap[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    heap[hole] = value;
}
