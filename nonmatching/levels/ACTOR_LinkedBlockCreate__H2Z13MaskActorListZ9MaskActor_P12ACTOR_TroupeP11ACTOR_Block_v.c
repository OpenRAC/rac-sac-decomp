/* LEVEL1.REL 0x236ED8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x236EDA. The body is 88 bytes in both builds.
 * The generated loop uses a different order for the layout and block
 * loads and different live registers. Recover the original storage
 * and stride expressions from another specialization before retrying.
 */

/* Initialize the free chain in an actor block. */

struct ActorLayout {
    unsigned int firstOffset;
    unsigned int stride;
};

struct ACTOR_Troupe {
    unsigned char unknown[0x14];
    const struct ActorLayout *layout;
};

struct ACTOR_Block {
    unsigned char unknown[0x0C];
    char *storage;
    unsigned int unused;
    unsigned int count;
};

struct ActorList {
    char *used;
    char *available;
};

void ACTOR_LinkedBlockCreate__H2Z13MaskActorListZ9MaskActor_P12ACTOR_TroupeP11ACTOR_Block_v(
    const struct ACTOR_Troupe *troupe, const struct ACTOR_Block *block)
{
    const struct ActorLayout *layout = troupe->layout;
    unsigned int count = block->count;
    unsigned int firstOffset = layout->firstOffset;
    struct ActorList *list = (struct ActorList *)block->storage;
    unsigned int stride = layout->stride;
    char *first = (char *)list + firstOffset;
    char *last = first + stride * (count - 1);
    char *actor = first;

    while (actor != last) {
        char *next = actor + stride;

        *(char **)(actor + 0x6C) = next;
        actor = next;
    }
    *(char **)(actor + 0x6C) = 0;
    list->available = first;
    list->used = 0;
}
