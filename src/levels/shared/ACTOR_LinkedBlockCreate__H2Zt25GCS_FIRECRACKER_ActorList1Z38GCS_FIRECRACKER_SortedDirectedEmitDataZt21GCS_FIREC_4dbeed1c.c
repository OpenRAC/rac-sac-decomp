/* ACTOR_LinkedBlockCreate__H2Zt25GCS_FIRECRACKER_ActorList1Z38GCS_FIRECRACKER_SortedDirectedEmitDataZt21GCS_FIRECRACKER_Actor1Z38GCS_FIRECRACKER_SortedDirectedEmitData_P12ACTOR_TroupeP11ACTOR_Block_v -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Threads every actor slot of a new block onto the block's free chain, ends
 * the chain with a null link, and leaves the used list empty.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/ACTOR_LinkedBlockCreate__H2Zt21FIRECRACKER_ActorList1Z26FIRECRACKER_SortedEmitDataZt17FIRECRACKER_Actor1Z26FIRE_1c7afc4f.c, the same routine.
 */

typedef struct ACTOR_Type {
    unsigned int actorOffset;       /* 0x00: first actor, from the block data */
    unsigned int actorSize;         /* 0x04: stride between actors */
} ACTOR_Type;

typedef struct ACTOR_Troupe {
    char pad_00[0x14];
    const ACTOR_Type *type;         /* 0x14 */
} ACTOR_Troupe;

typedef struct ACTOR_Block {
    char pad_00[0xC];
    char *data;                     /* 0x0C */
    int pad_10;
    unsigned int count;             /* 0x14 */
} ACTOR_Block;

typedef struct GCS_FIRECRACKER_Actor {
    struct GCS_FIRECRACKER_Actor *next; /* 0x00 */
} GCS_FIRECRACKER_Actor;

typedef struct GCS_FIRECRACKER_ActorList {
    GCS_FIRECRACKER_Actor *used;        /* 0x00 */
    GCS_FIRECRACKER_Actor *free;        /* 0x04 */
} GCS_FIRECRACKER_ActorList;

void ACTOR_LinkedBlockCreate__H2Zt25GCS_FIRECRACKER_ActorList1Z38GCS_FIRECRACKER_SortedDirectedEmitDataZt21GCS_FIRECRACKER_Actor1Z38GCS_FIRECRACKER_SortedDirectedEmitData_P12ACTOR_TroupeP11ACTOR_Block_v(const ACTOR_Troupe *troupe, const ACTOR_Block *block)
{
    const ACTOR_Type *type = troupe->type;
    unsigned int count = block->count;
    GCS_FIRECRACKER_ActorList *list = (GCS_FIRECRACKER_ActorList *)block->data;
    char *first = (char *)list + type->actorOffset;
    unsigned int size = type->actorSize;
    char *last = first;
    char *actor = first;

    last += size * (count - 1);
    while (actor != last) {
        char *next = actor + size;
        ((GCS_FIRECRACKER_Actor *)actor)->next = (GCS_FIRECRACKER_Actor *)next;
        actor = next;
    }
    ((GCS_FIRECRACKER_Actor *)actor)->next = 0;
    list->free = (GCS_FIRECRACKER_Actor *)first;
    list->used = 0;
}
