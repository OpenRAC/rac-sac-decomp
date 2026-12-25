/* PirateShared_TerminateMoby__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a pirate out of the world grid and gives back its entry in the
 * enemy controller, lowering the chase count when the entry was chasing.
 */

typedef struct GridLink {
    struct GridLink *next;              /* 0x00 */
    char pad_04[0x10];
    struct GridLink *previous;          /* 0x14 */
} GridLink;

typedef struct ControllerEntry {
    char pad_00[0x1A];
    unsigned short flags;               /* 0x1A: 1 chasing */
    char pad_1C[4];
} ControllerEntry;

typedef struct ControllerData {
    ControllerEntry entries[12];        /* 0x000 */
    char pad_180[0x14];
    unsigned char chaseCount;           /* 0x194 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;               /* 0x58 */
} ControllerMoby;

typedef struct PirateContent {
    char pad_00[8];
    GridLink link;                      /* 0x08 */
    char pad_20[0x10];
    ControllerMoby *controller;         /* 0x30 */
    char pad_34[4];
    int slot;                           /* 0x38 */
} PirateContent;

typedef struct Moby {
    char pad_00[0x58];
    PirateContent *content;             /* 0x58 */
} Moby;

extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void Unlink(GridLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

void PirateShared_TerminateMoby__FP4Moby(Moby *self)
{
    PirateContent *content = self->content;

    Unlink(&content->link);
    if (content->slot != 0xFF) {
        ControllerData *data = content->controller->data;
        ControllerEntry *entry = &data->entries[content->slot];

        if (entry->flags & 1) {
            data->chaseCount--;
        }
        memset(entry, 0, sizeof(ControllerEntry));
        content->slot = 0xFF;
    }
}
