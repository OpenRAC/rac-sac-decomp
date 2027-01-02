/* func_L10_113160 -- 124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances every object of every group in the list by one frame.
 */

typedef struct UpdaterVtbl {
    char pad_00[0x38];
    short updateDelta;                      /* 0x38 */
    short updateIndex;
    void (*update)(void *self, float dt);   /* 0x3C */
} UpdaterVtbl;

typedef struct Updater {
    char pad_00[0x24];
    UpdaterVtbl *vtbl;                      /* 0x24 */
} Updater;

typedef struct Member {
    char pad_00[0x5C];
    struct Member *next;                    /* 0x5C */
    char pad_60[8];
    Updater *updater;                       /* 0x68 */
} Member;

typedef struct Group {
    Member *first;                          /* 0x00 */
} Group;

typedef struct GroupNode {
    struct GroupNode *next;                 /* 0x00 */
    char pad_04[8];
    Group *group;                           /* 0x0C */
} GroupNode;

typedef struct GroupList {
    char pad_00[8];
    GroupNode *first;                       /* 0x08 */
} GroupList;

static __inline__ void Update(Updater *self, float dt)
{
    self->vtbl->update((char *)self + self->vtbl->updateDelta, dt);
}

void func_L10_113160(GroupList *self)
{
    GroupNode *node;

    for (node = self->first; node != 0; node = node->next) {
        Member *member = node->group->first;

        while (member != 0) {
            Updater *updater = member->updater;

            member = member->next;
            Update(updater, 1.0f / 25.0f);
        }
    }
}
