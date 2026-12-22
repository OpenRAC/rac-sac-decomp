/* ACTOR_LinkedBlockCreate__H2Z26ContagiousCharge_actorListZ22ContagiousCharge_actor_P12ACTOR_TroupeP11ACTOR_Block_v -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Threads every contagious-charge actor slot of a new block onto the
 * block's free list.
 *
 * Adapted from src/levels/shared/ACTOR_LinkedBlockCreate__H2Z18Teleport_actorListZ14Teleport_actor_P12ACTOR_TroupeP11ACTOR_Block_v.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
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

typedef struct Teleport_actor {
    char pad_00[0x24];
    struct Teleport_actor *next;    /* 0x24 */
} Teleport_actor;

typedef struct Teleport_actorList {
    Teleport_actor *used;           /* 0x00 */
    Teleport_actor *free;           /* 0x04 */
} Teleport_actorList;

void ACTOR_LinkedBlockCreate__H2Z26ContagiousCharge_actorListZ22ContagiousCharge_actor_P12ACTOR_TroupeP11ACTOR_Block_v(const ACTOR_Troupe *troupe, const ACTOR_Block *block)
{
    const ACTOR_Type *type = troupe->type;
    unsigned int count = block->count;
    Teleport_actorList *list = (Teleport_actorList *)block->data;
    char *first = (char *)list + type->actorOffset;
    unsigned int size = type->actorSize;
    char *last = first;
    char *actor = first;

    last += size * (count - 1);
    while (actor != last) {
        char *next = actor + size;
        ((Teleport_actor *)actor)->next = (Teleport_actor *)next;
        actor = next;
    }
    ((Teleport_actor *)actor)->next = 0;
    list->free = (Teleport_actor *)first;
    list->used = 0;
}
