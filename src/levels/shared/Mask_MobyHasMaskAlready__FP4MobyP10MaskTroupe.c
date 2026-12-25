/* Mask_MobyHasMaskAlready__FP4MobyP10MaskTroupe -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a moby already wears a mask of a troupe.
 *
 * The moby's effect manager is fetched but its value is not used.
 */

typedef struct Moby Moby;
struct EffectCallbackManager;

typedef struct MobyFuncs {
    char pad_00[0x60];
    struct EffectCallbackManager *(*getEffectManager)(Moby *moby); /* 0x60 */
} MobyFuncs;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyFuncs *funcs;         /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
};

typedef struct MaskActor {
    char pad_00[0x68];
    Moby *wearer;                   /* 0x68 */
    struct MaskActor *next;         /* 0x6C */
} MaskActor;

typedef struct MaskActorList {
    MaskActor *used;                /* 0x00 */
} MaskActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;        /* 0x00 */
    char pad_04[8];
    MaskActorList *list;            /* 0x0C */
} ActorBlock;

typedef struct MaskTroupe {
    char pad_00[8];
    ActorBlock *blocks;             /* 0x08 */
} MaskTroupe;

int Mask_MobyHasMaskAlready__FP4MobyP10MaskTroupe(Moby *moby, MaskTroupe *troupe)
{
    ActorBlock *block;
    MaskActor *actor;

    if (moby->type->funcs->getEffectManager == 0)
        return 0;
    moby->type->funcs->getEffectManager(moby);
    for (block = troupe->blocks; block != 0; block = block->next) {
        for (actor = block->list->used; actor != 0; actor = actor->next) {
            if (actor->wearer == moby)
                return 1;
        }
    }
    return 0;
}
