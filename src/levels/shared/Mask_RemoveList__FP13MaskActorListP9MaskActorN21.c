/* Mask_RemoveList__FP13MaskActorListP9MaskActorN21 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a mask actor out of the used list: deletes the object it holds, unlinks
 * it and puts it on the free list.
 */

typedef struct VMethod {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void (*func)(void *self);   /* 0x4 */
} VMethod;

typedef struct Mask {
    char pad_00[0xC];
    const VMethod *vtbl;        /* 0xC */
} Mask;

typedef struct MaskActor {
    char pad_00[0x10];
    Mask *mask;                 /* 0x10 */
    char pad_14[0x58];
    struct MaskActor *next;     /* 0x6C */
} MaskActor;

typedef struct MaskActorList {
    MaskActor *used;            /* 0x0 */
    MaskActor *free;            /* 0x4 */
} MaskActorList;

void Mask_RemoveList__FP13MaskActorListP9MaskActorN21(MaskActorList *list, MaskActor *actor, MaskActor *previous, MaskActor *next)
{
    if (actor->mask != 0) {
        Mask *mask = actor->mask;

        mask->vtbl[2].func((char *)mask + mask->vtbl[2].delta);
        actor->mask = 0;
    }
    if (previous != 0) {
        previous->next = next;
    } else {
        list->used = next;
    }
    actor->next = list->free;
    list->free = actor;
}
