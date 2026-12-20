/* ACTOR_LinkedBlockCreate__H2Z22WalloperBurn_actorListZ18WalloperBurn_actor_P12ACTOR_TroupeP11ACTOR_Block_v -- 88 bytes.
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

typedef struct WalloperBurn_actor {
    char pad_00[0x20];
    struct WalloperBurn_actor *next; /* 0x20 */
} WalloperBurn_actor;

typedef struct WalloperBurn_actorList {
    WalloperBurn_actor *used;       /* 0x00 */
    WalloperBurn_actor *free;       /* 0x04 */
} WalloperBurn_actorList;

void ACTOR_LinkedBlockCreate__H2Z22WalloperBurn_actorListZ18WalloperBurn_actor_P12ACTOR_TroupeP11ACTOR_Block_v(const ACTOR_Troupe *troupe, const ACTOR_Block *block)
{
    const ACTOR_Type *type = troupe->type;
    unsigned int count = block->count;
    WalloperBurn_actorList *list = (WalloperBurn_actorList *)block->data;
    char *first = (char *)list + type->actorOffset;
    unsigned int size = type->actorSize;
    char *last = first;
    char *actor = first;

    last += size * (count - 1);
    while (actor != last) {
        char *next = actor + size;
        ((WalloperBurn_actor *)actor)->next = (WalloperBurn_actor *)next;
        actor = next;
    }
    ((WalloperBurn_actor *)actor)->next = 0;
    list->free = (WalloperBurn_actor *)first;
    list->used = 0;
}
