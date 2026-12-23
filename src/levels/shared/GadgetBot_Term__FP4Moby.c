/* GadgetBot_Term__FP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the bot out of the collision grid, ends its effects, frees its navigation slot and
 * its health bar, and shuts down both state machines.
 */

struct Moby;
struct Effect;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
    char pad_18[4];
} WorldGridTransientLink;

typedef struct VEntry {
    short delta;
    short index;
    int (*func)(void *self, struct Moby *moby);
} VEntry;

typedef struct VoidVEntry {
    short delta;
    short index;
    void (*func)(void *self, struct Moby *moby);
} VoidVEntry;

typedef struct EffectVTable {
    char pad_00[0x10];
    VoidVEntry remove;              /* 0x10 */
    char pad_18[8];
    VEntry stop;                    /* 0x20 */
} EffectVTable;

typedef struct Effect {
    char pad_00[8];
    EffectVTable *vtbl;             /* 0x08 */
} Effect;

typedef struct EffectMan {
    Effect *first;                  /* 0x00 */
} EffectMan;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct NavSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} NavSlot;

typedef struct NavAreaState {
    NavSlot slots[12];              /* 0x000, the count is a guess */
    char pad_180[0x14];
    unsigned char numActive;        /* 0x194 */
} NavAreaState;

typedef struct NavArea {
    char pad_00[0x58];
    NavAreaState *state;            /* 0x58 */
} NavArea;

typedef struct GadgetBotParams {
    char pad_00[0x34];
    NavArea *navArea;               /* 0x34 */
} GadgetBotParams;

typedef struct GadgetBotData {
    char pad_00[4];
    WorldGridTransientLink link;    /* 0x04 */
    EffectMan effects;              /* 0x20 */
    StateMachine botMachine;        /* 0x24 */
    StateMachine playerMachine;     /* 0x38 */
    char pad_4C[0x1BC];
    unsigned int navSlot;           /* 0x208 */
    char pad_20C[0xC];
    int healthBar;                  /* 0x218 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x54];
    GadgetBotParams *params;        /* 0x54 */
    GadgetBotData *data;            /* 0x58 */
} Moby;

extern void *memset(void *dst, int value, unsigned int size);
extern void HUD3DHEALTHBAR_Remove__FUi(unsigned int id);
extern void Terminate__12StateMachine(StateMachine *machine);

#define VCALL(obj, method, arg) \
    ((obj)->vtbl->method.func((char *)(obj) + (obj)->vtbl->method.delta, (arg)))

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void RemoveAll(EffectMan *man, Moby *moby)
{
    Effect *effect;

    while (man->first != 0) {
        effect = man->first;
        VCALL(effect, stop, moby);
        VCALL(effect, remove, moby);
    }
}

static __inline__ void FreeSlot(NavAreaState *area, unsigned int index)
{
    NavSlot *slot = &area->slots[index];

    if (slot->flags & 1) {
        area->numActive--;
    }
    memset(slot, 0, sizeof(NavSlot));
}

void GadgetBot_Term__FP4Moby(Moby *self)
{
    GadgetBotData *data = self->data;
    GadgetBotParams *params = self->params;

    Unlink(&data->link);
    RemoveAll(&data->effects, self);
    if (data->navSlot != 0xFF) {
        FreeSlot(params->navArea->state, data->navSlot);
    }
    if (data->healthBar != -1) {
        HUD3DHEALTHBAR_Remove__FUi(data->healthBar);
    }
    Terminate__12StateMachine(&data->botMachine);
    Terminate__12StateMachine(&data->playerMachine);
}
