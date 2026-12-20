/* ACTOR_LinkedBlockCreate__H2Z20GCSPOPPLER_ActorListZ16GCSPOPPLER_Actor_P12ACTOR_TroupeP11ACTOR_Block_v -- 88 bytes.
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

typedef struct GCSPOPPLER_Actor {
    struct GCSPOPPLER_Actor *next; /* 0x00 */
} GCSPOPPLER_Actor;

typedef struct GCSPOPPLER_ActorList {
    GCSPOPPLER_Actor *used;        /* 0x00 */
    GCSPOPPLER_Actor *free;        /* 0x04 */
} GCSPOPPLER_ActorList;

void ACTOR_LinkedBlockCreate__H2Z20GCSPOPPLER_ActorListZ16GCSPOPPLER_Actor_P12ACTOR_TroupeP11ACTOR_Block_v(const ACTOR_Troupe *troupe, const ACTOR_Block *block)
{
    const ACTOR_Type *type = troupe->type;
    unsigned int count = block->count;
    GCSPOPPLER_ActorList *list = (GCSPOPPLER_ActorList *)block->data;
    char *first = (char *)list + type->actorOffset;
    unsigned int size = type->actorSize;
    char *last = first;
    char *actor = first;

    last += size * (count - 1);
    while (actor != last) {
        char *next = actor + size;
        ((GCSPOPPLER_Actor *)actor)->next = (GCSPOPPLER_Actor *)next;
        actor = next;
    }
    ((GCSPOPPLER_Actor *)actor)->next = 0;
    list->free = (GCSPOPPLER_Actor *)first;
    list->used = 0;
}
