/* BaseActor_Destroy__FP12ACTOR_Troupe -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the object of every actor in the blocks of a troupe and brings the count of
 * each block up to date.
 */

typedef struct ActorObjectVtable {
    char pad_00[0x10];
    short destroyOffset;            /* 0x10 */
    short pad_12;
    void (*destroy)(void *self);    /* 0x14 */
} ActorObjectVtable;

typedef struct ActorObject {
    char pad_00[0xC];
    const ActorObjectVtable *vtable;    /* 0x0C */
} ActorObject;

typedef struct BaseActor {
    char pad_00[0x30];
    ActorObject *object;            /* 0x30 */
} BaseActor;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    BaseActor *actors;              /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;            /* 0x08 */
} ACTOR_Troupe;

static __inline__ void DestroyObject(ActorObject *self)
{
    self->vtable->destroy((char *)self + self->vtable->destroyOffset);
}

void BaseActor_Destroy__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ACTOR_Block *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        BaseActor *actor = block->actors;
        BaseActor *end = actor + block->count;

        do {
            if (actor->object != 0) {
                DestroyObject(actor->object);
                actor->object = 0;
            }
            actor++;
        } while (actor != end);
        block->count = end - block->actors;
    }
}
