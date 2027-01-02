/* func_L10_113EC0 -- 192 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Animates every accumulator of the manager, then updates the object of each entry in
 * its groups by a twenty-fifth of a second.
 */

typedef struct LWANIM_Accumulator {
    char pad_00[0x44];
} LWANIM_Accumulator;

typedef struct AnimatedItem {
    char pad_00[0x1C];
    LWANIM_Accumulator accumulator; /* 0x1C */
} AnimatedItem;

typedef struct ObjectVtbl {
    char pad_00[0x38];
    short updateDelta;              /* 0x38 */
    short updateIndex;              /* 0x3A */
    void (*update)(void *self, float dt); /* 0x3C */
} ObjectVtbl;

typedef struct Object {
    char pad_00[0x24];
    const ObjectVtbl *vtbl;         /* 0x24 */
} Object;

typedef struct Entry {
    char pad_00[0x40];
    struct Entry *next;             /* 0x40 */
    char pad_44[8];
    Object *object;                 /* 0x4C */
} Entry;

typedef struct EntryList {
    Entry *first;                   /* 0x00 */
} EntryList;

typedef struct Group {
    struct Group *next;             /* 0x00 */
    char pad_04[8];
    EntryList *entries;             /* 0x0C */
} Group;

typedef struct Manager {
    char pad_00[8];
    Group *groups;                  /* 0x08 */
    char pad_0C[0x10];
    AnimatedItem *items;            /* 0x1C */
    int numItems;                   /* 0x20 */
} Manager;

extern void LWANIM_AccumulatorAnimate__FP18LWANIM_Accumulator(LWANIM_Accumulator *accumulator);

void func_L10_113EC0(Manager *self)
{
    AnimatedItem *item;
    AnimatedItem *end;
    Group *group;
    Entry *entry;

    end = self->items + self->numItems;
    for (item = self->items; item != end; item++)
        LWANIM_AccumulatorAnimate__FP18LWANIM_Accumulator(&item->accumulator);

    for (group = self->groups; group != 0; group = group->next) {
        for (entry = group->entries->first; entry != 0;) {
            Object *object = entry->object;

            entry = entry->next;
            object->vtbl->update((char *)object + object->vtbl->updateDelta, 1.0f / 25.0f);
        }
    }
}
