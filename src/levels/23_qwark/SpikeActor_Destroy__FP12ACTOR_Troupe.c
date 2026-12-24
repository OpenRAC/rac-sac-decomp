/* SpikeActor_Destroy__FP12ACTOR_Troupe -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the drawing object of every spike in every block of the troupe and
 * recounts the spikes of each block.
 */

struct ApeObj;

typedef struct ApeObjVtbl {
    char pad_00[0x10];
    short releaseDelta;             /* 0x10 */
    short releaseIndex;             /* 0x12 */
    void (*release)(void *self);    /* 0x14 */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjVtbl *vtbl;               /* 0x0C */
} ApeObj;

typedef struct SpikeActor {
    char pad_00[0x50];
    ApeObj *object;                 /* 0x50 */
} SpikeActor;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    SpikeActor *actors;             /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;            /* 0x08 */
} ACTOR_Troupe;

static __inline__ void ReleaseObject(ApeObj *object)
{
    object->vtbl->release((char *)object + object->vtbl->releaseDelta);
}

void SpikeActor_Destroy__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ACTOR_Block *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        SpikeActor *actor = block->actors;
        SpikeActor *end = actor + block->count;

        do {
            if (actor->object != 0) {
                ReleaseObject(actor->object);
                actor->object = 0;
            }
            actor++;
        } while (actor != end);
        block->count = end - block->actors;
    }
}
