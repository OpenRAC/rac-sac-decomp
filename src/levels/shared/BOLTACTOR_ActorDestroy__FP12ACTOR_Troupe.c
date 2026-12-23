/* BOLTACTOR_ActorDestroy__FP12ACTOR_Troupe -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the physics ball of every bolt in the troupe.
 */

typedef struct Ball Ball;

typedef struct BallVTable {
    char pad_00[0x10];
    short destroyDelta;          /* 0x10 */
    short destroyIndex;          /* 0x12 */
    void (*destroy)(void *self); /* 0x14 */
} BallVTable;

struct Ball {
    char pad_00[0xC];
    BallVTable *vtable;          /* 0x0C */
};

typedef struct BoltActor {
    char pad_00[0x10];
    Ball *ball;                  /* 0x10 */
    char pad_14[0x9C - 0x14];
} BoltActor;

typedef struct ActorBlock {
    struct ActorBlock *next;     /* 0x00 */
    char pad_04[8];
    BoltActor *actors;           /* 0x0C */
    int count;                   /* 0x10 */
} ActorBlock;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;          /* 0x08 */
} ACTOR_Troupe;

void BOLTACTOR_ActorDestroy__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ActorBlock *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        BoltActor *actor = block->actors;
        BoltActor *end = actor + block->count;

        do {
            if (actor != 0 && actor->ball != 0) {
                Ball *ball = actor->ball;

                ball->vtable->destroy((char *)ball + ball->vtable->destroyDelta);
                actor->ball = 0;
            }
            actor++;
        } while (actor != end);
    }
}
