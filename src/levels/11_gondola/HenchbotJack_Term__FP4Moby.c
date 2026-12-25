/* HenchbotJack_Term__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the henchbot: gives back its attack slot in the enemy controller and
 * takes it out of the world grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaAmoeboid_Term__FP4Moby.c.
 */

typedef struct GridLink {
    struct GridLink *next;          /* 0x00 */
    char pad_04[0x10];
    struct GridLink **previous;     /* 0x14 */
} GridLink;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];           /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive;        /* 0x194 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;           /* 0x58 */
} ControllerMoby;

typedef struct JackData {
    char pad_00[8];
    GridLink link;                  /* 0x08 */
    char pad_20[0x34];
    unsigned int slot;              /* 0x54 */
    ControllerMoby *controller;     /* 0x58 */
    char pad_5C[0x30];
    unsigned char moved;            /* 0x8C */
} JackData;

typedef struct Moby {
    char pad_00[0x58];
    JackData *data;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern void *memset(void *dst, int value, unsigned int size);

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(ControllerMoby *controller, unsigned int slot)
{
    if (slot != 0xFF) {
        ControllerData *data = controller->data;
        AttackSlot *entry = &data->slots[slot];

        if (entry->flags & 1)
            data->numActive--;
        memset(entry, 0, sizeof(AttackSlot));
    }
}

static __inline__ void UnlinkTransient(GridLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void HenchbotJack_Term__FP4Moby(Moby *self)
{
    JackData *data = self->data;

    if (data->controller != 0)
        ReleaseSlot(data->controller, data->slot);
    UnlinkTransient(&data->link);
}
