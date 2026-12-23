/* FIRECRACKER_Translate__FP24FIRECRACKER_SortedTroupePC4VEC3 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every firecracker of a sorted troupe by an offset.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct FirecrackerActor {
    struct FirecrackerActor *next;  /* 0x00 */
    VEC3 pos;                       /* 0x04 */
} FirecrackerActor;

typedef struct FirecrackerList {
    FirecrackerActor *head;         /* 0x00 */
} FirecrackerList;

typedef struct FirecrackerNode {
    struct FirecrackerNode *next;   /* 0x00 */
    char pad_04[8];
    FirecrackerList *actors;        /* 0x0C */
} FirecrackerNode;

typedef struct FIRECRACKER_SortedTroupe {
    char pad_00[8];
    FirecrackerNode *nodes;         /* 0x08 */
} FIRECRACKER_SortedTroupe;

static __inline__ void AddVec(VEC3 *d, const VEC3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

void FIRECRACKER_Translate__FP24FIRECRACKER_SortedTroupePC4VEC3(FIRECRACKER_SortedTroupe *troupe, const VEC3 *offset)
{
    FirecrackerNode *node;
    FirecrackerActor *actor;

    for (node = troupe->nodes; node != 0; node = node->next) {
        for (actor = node->actors->head; actor != 0; actor = actor->next) {
            AddVec(&actor->pos, offset);
        }
    }
}
