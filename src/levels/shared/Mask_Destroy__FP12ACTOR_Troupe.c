/* Mask_Destroy__FP12ACTOR_Troupe -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes every mask of a troupe off its wearer and puts its actor on the free list.
 *
 * The actor just removed serves as the previous one of the next, so its free list link is
 * written again, as in the original code. The answer of DetachEffect is not used.
 */

typedef struct Moby Moby;
struct EffectCallback;

typedef struct Mask {
    struct EffectCallback *previous;    /* 0x00 */
    struct EffectCallback *next;    /* 0x04 */
    const void *vtbl;               /* 0x08 */
    char pad_0C[0x40];
    unsigned char hasMatrix;        /* 0x4C */
    char pad_4D[7];
} Mask;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)(void *self);       /* 0x04 */
} VMethod;

typedef struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtbl;            /* 0x0C */
} ApeObj;

typedef struct MaskActor {
    char pad_00[0x10];
    ApeObj *object;                 /* 0x10 */
    Mask mask;                      /* 0x14 */
    Moby *wearer;                   /* 0x68 */
    struct MaskActor *next;         /* 0x6C */
} MaskActor;

typedef struct MaskActorList {
    MaskActor *used;                /* 0x00 */
    MaskActor *free;                /* 0x04 */
} MaskActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;        /* 0x00 */
    char pad_04[8];
    MaskActorList *list;            /* 0x0C */
} ActorBlock;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;             /* 0x08 */
} ACTOR_Troupe;

extern int DetachEffect__14EffectCallbackP4Moby(Mask *self, Moby *moby);
extern void KillEffect__4MaskP4Moby(Mask *self, Moby *moby);

static __inline__ void RemoveList(MaskActorList *list, MaskActor *actor, MaskActor *previous, MaskActor *next)
{
    if (actor->object != 0) {
        ApeObj *object = actor->object;

        object->vtbl[2].func((char *)object + object->vtbl[2].delta);
        actor->object = 0;
    }
    if (previous != 0) {
        previous->next = next;
    } else {
        list->used = next;
    }
    actor->next = list->free;
    list->free = actor;
}

void Mask_Destroy__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ActorBlock *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        MaskActorList *list = block->list;
        MaskActor *actor = list->used;
        MaskActor *previous = 0;

        while (actor != 0) {
            MaskActor *next = actor->next;

            DetachEffect__14EffectCallbackP4Moby(&actor->mask, actor->wearer);
            KillEffect__4MaskP4Moby(&actor->mask, actor->wearer);
            RemoveList(list, actor, previous, next);
            previous = actor;
            actor = next;
        }
    }
}
