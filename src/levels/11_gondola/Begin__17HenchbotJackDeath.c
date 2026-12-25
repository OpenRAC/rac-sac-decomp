/* Begin__17HenchbotJackDeath -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death: gives back the attack slot in the enemy controller, makes
 * the henchbot not solid and takes it out of the world grid.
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
    int flags;                      /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void UnlinkTransient(GridLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

/* Frees the henchbot's attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(Moby *moby, JackData *data)
{
    if (data->slot != 0xFF) {
        ControllerData *controller = data->controller->data;
        AttackSlot *entry = &controller->slots[data->slot];

        if (entry->flags & 1)
            controller->numActive--;
        memset(entry, 0, sizeof(AttackSlot));
        moby->flags &= ~0x10;
        data->slot = 0xFF;
    }
}

void Begin__17HenchbotJackDeath(State *self)
{
    Moby *moby = self->machine->moby;
    JackData *data = moby->data;

    ReleaseSlot(moby, data);
    moby->flags |= 8;
    UnlinkTransient(&data->link);
    data->moved = 0;
}
