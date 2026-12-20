/* GCS_FIRECRACKER_SortedTrailActorUpdate__FP12ACTOR_Troupe -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0F0270.c (commit 3470a58cb).
 */

typedef struct Item Item;
struct Item { Item *next; unsigned char b4; };
typedef struct Pool { Item *first; Item *free; } Pool;
typedef struct Node Node;
struct Node { Node *next; char pad04[8]; Pool *pool; int count; };
typedef struct Obj { char pad00[8]; Node *nodes; } Obj;
extern void GCS_FIRECRACKER_DestroyActor__FP32GCS_FIRECRACKER_SortedTrailActor(Item *it);
void GCS_FIRECRACKER_SortedTrailActorUpdate__FP12ACTOR_Troupe(Obj *o)
{
    Node *n;
    Pool *pool;
    Item **slot;
    Item *it;
    Item *next;
    int count;
    for (n = o->nodes; n != 0; n = n->next) {
        pool = n->pool;
        count = n->count;
        slot = &pool->first;
        for (it = pool->first; it != 0; it = next) {
            next = it->next;
            if (it->b4 != 0) {
                GCS_FIRECRACKER_DestroyActor__FP32GCS_FIRECRACKER_SortedTrailActor(it);
                count--;
                *slot = next;
                it->next = pool->free;
                pool->free = it;
            } else {
                slot = &it->next;
            }
        }
        n->count = count;
    }
}
