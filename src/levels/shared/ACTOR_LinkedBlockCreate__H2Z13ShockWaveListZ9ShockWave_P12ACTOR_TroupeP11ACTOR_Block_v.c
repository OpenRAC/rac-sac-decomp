/* ACTOR_LinkedBlockCreate__H2Z13ShockWaveListZ9ShockWave_P12ACTOR_TroupeP11ACTOR_Block_v -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Threads every shock wave slot of a new block onto the block's free chain,
 * ends the chain with a null link, and leaves the used list empty.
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

typedef struct ShockWave {
    char pad_000[0x2A4];
    struct ShockWave *next;         /* 0x2A4 */
} ShockWave;

typedef struct ShockWaveList {
    ShockWave *used;                /* 0x00 */
    ShockWave *free;                /* 0x04 */
} ShockWaveList;

void ACTOR_LinkedBlockCreate__H2Z13ShockWaveListZ9ShockWave_P12ACTOR_TroupeP11ACTOR_Block_v(const ACTOR_Troupe *troupe, const ACTOR_Block *block)
{
    const ACTOR_Type *type = troupe->type;
    unsigned int count = block->count;
    ShockWaveList *list = (ShockWaveList *)block->data;
    char *first = (char *)list + type->actorOffset;
    unsigned int size = type->actorSize;
    char *last = first;
    char *actor = first;

    last += size * (count - 1);
    while (actor != last) {
        char *next = actor + size;
        ((ShockWave *)actor)->next = (ShockWave *)next;
        actor = next;
    }
    ((ShockWave *)actor)->next = 0;
    list->free = (ShockWave *)first;
    list->used = 0;
}
