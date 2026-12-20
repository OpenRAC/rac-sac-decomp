/* ACTOR_LinkedBlockCreate__H2Z25BackgroundPersonActorListZ21BackgroundPersonActor_P12ACTOR_TroupeP11ACTOR_Block_v -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Threads every actor slot of a new block onto the block's free chain, ends
 * the chain with a null link, and leaves the used list empty.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ACTOR_LinkedBlockCreate__H2Zt21FIRECRACKER_ActorList1Z26FIRECRACKER_SortedEmitDataZt17FIRECRACKER_Actor1Z26FIRE_1c7afc4f.c.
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

typedef struct BackgroundPersonActor {
    char pad_00[0x5C];
    struct BackgroundPersonActor *next; /* 0x5C */
} BackgroundPersonActor;

typedef struct BackgroundPersonActorList {
    BackgroundPersonActor *used;    /* 0x00 */
    BackgroundPersonActor *free;    /* 0x04 */
} BackgroundPersonActorList;

void ACTOR_LinkedBlockCreate__H2Z25BackgroundPersonActorListZ21BackgroundPersonActor_P12ACTOR_TroupeP11ACTOR_Block_v(const ACTOR_Troupe *troupe, const ACTOR_Block *block)
{
    const ACTOR_Type *type = troupe->type;
    unsigned int count = block->count;
    BackgroundPersonActorList *list = (BackgroundPersonActorList *)block->data;
    char *first = (char *)list + type->actorOffset;
    unsigned int size = type->actorSize;
    char *last = first;
    char *actor = first;

    last += size * (count - 1);
    while (actor != last) {
        char *next = actor + size;
        ((BackgroundPersonActor *)actor)->next = (BackgroundPersonActor *)next;
        actor = next;
    }
    ((BackgroundPersonActor *)actor)->next = 0;
    list->free = (BackgroundPersonActor *)first;
    list->used = 0;
}
