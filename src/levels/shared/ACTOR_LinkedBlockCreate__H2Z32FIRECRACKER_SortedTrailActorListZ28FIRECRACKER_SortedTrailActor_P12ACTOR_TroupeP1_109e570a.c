/* ACTOR_LinkedBlockCreate__H2Z32FIRECRACKER_SortedTrailActorListZ28FIRECRACKER_SortedTrailActor_P12ACTOR_TroupeP11ACTOR_Block_v -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Threads every actor slot of a new block onto the block's free chain, ends
 * the chain with a null link, and leaves the used list empty.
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

typedef struct FIRECRACKER_SortedTrailActor {
    struct FIRECRACKER_SortedTrailActor *next; /* 0x00 */
} FIRECRACKER_SortedTrailActor;

typedef struct FIRECRACKER_SortedTrailActorList {
    FIRECRACKER_SortedTrailActor *used;        /* 0x00 */
    FIRECRACKER_SortedTrailActor *free;        /* 0x04 */
} FIRECRACKER_SortedTrailActorList;

void ACTOR_LinkedBlockCreate__H2Z32FIRECRACKER_SortedTrailActorListZ28FIRECRACKER_SortedTrailActor_P12ACTOR_TroupeP11ACTOR_Block_v(const ACTOR_Troupe *troupe, const ACTOR_Block *block)
{
    const ACTOR_Type *type = troupe->type;
    unsigned int count = block->count;
    FIRECRACKER_SortedTrailActorList *list = (FIRECRACKER_SortedTrailActorList *)block->data;
    char *first = (char *)list + type->actorOffset;
    unsigned int size = type->actorSize;
    char *last = first;
    char *actor = first;

    last += size * (count - 1);
    while (actor != last) {
        char *next = actor + size;
        ((FIRECRACKER_SortedTrailActor *)actor)->next = (FIRECRACKER_SortedTrailActor *)next;
        actor = next;
    }
    ((FIRECRACKER_SortedTrailActor *)actor)->next = 0;
    list->free = (FIRECRACKER_SortedTrailActor *)first;
    list->used = 0;
}
