/* MaskActor_Update__FP12ACTOR_Troupe -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the masks of a troupe. While the cheat that belongs to the troupe
 * (12 or 13) is active, only masks without a moby or whose moby has flag 0x20
 * set are removed.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct Mask {
    char pad_00[0x54];
    Moby *moby;                     /* 0x54 */
} Mask;

typedef struct MaskActor {
    char pad_00[0x14];
    Mask mask;                      /* 0x14 */
    struct MaskActor *next;         /* 0x6C */
} MaskActor;

typedef struct MaskActorList {
    MaskActor *used;                /* 0x0 */
    MaskActor *free;                /* 0x4 */
} MaskActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x0 */
    char pad_04[0x8];
    MaskActorList *list;            /* 0xC */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[0x8];
    ACTOR_Block *blocks;            /* 0x8 */
} ACTOR_Troupe;

extern ACTOR_Troupe D_L01_003B24C8;
extern ACTOR_Troupe D_L01_003B24F0;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern int DetachEffect__14EffectCallbackP4Moby(Mask *self, Moby *moby);
extern void KillEffect__4MaskP4Moby(Mask *self, Moby *moby);
extern void Mask_RemoveList__FP13MaskActorListP9MaskActorN21(MaskActorList *list, MaskActor *actor, MaskActor *previous, MaskActor *next);

void MaskActor_Update__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    int active = 0;
    ACTOR_Block *block;

    if ((troupe == &D_L01_003B24C8 && CHEAT_IsActive__FUi(12)) || (troupe == &D_L01_003B24F0 && CHEAT_IsActive__FUi(13))) {
        active = 1;
    }
    for (block = troupe->blocks; block != 0; block = block->next) {
        MaskActorList *list = block->list;
        MaskActor *previous = 0;
        MaskActor *actor;
        MaskActor *next;

        for (actor = list->used; actor != 0; actor = next) {
            next = actor->next;
            if (actor->mask.moby == 0) {
                Mask_RemoveList__FP13MaskActorListP9MaskActorN21(list, actor, previous, next);
            } else if (!active || (actor->mask.moby->flags & 0x20)) {
                DetachEffect__14EffectCallbackP4Moby(&actor->mask, actor->mask.moby);
                KillEffect__4MaskP4Moby(&actor->mask, actor->mask.moby);
                Mask_RemoveList__FP13MaskActorListP9MaskActorN21(list, actor, previous, next);
            } else {
                previous = actor;
            }
        }
    }
}
