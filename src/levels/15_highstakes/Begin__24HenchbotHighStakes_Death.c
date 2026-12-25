/* Begin__24HenchbotHighStakes_Death -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death of the henchbot: gives up its entry in the enemy controller, which
 * counts one chaser less if the henchbot was one, and marks the henchbot as dead.
 */

typedef struct Moby Moby;

extern void *memset(void *dst, int value, unsigned int size);

typedef struct EnemyEntry {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemyEntry;

typedef struct EnemyControllerState {
    EnemyEntry entries[12];         /* 0x000 */
    char pad_180[0x14];
    unsigned char chaserCount;      /* 0x194 */
} EnemyControllerState;

typedef struct HenchbotState {
    char pad_00[0x20];
    Moby *controller;               /* 0x20 */
    int controllerIndex;            /* 0x24 */
} HenchbotState;

struct Moby {
    char pad_00[0x58];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotHighStakes_Death {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotHighStakes_Death;

static __inline__ void RemoveEnemy(Moby *controller, int index)
{
    EnemyControllerState *state = controller->state;
    EnemyEntry *entry = &state->entries[index];

    if (entry->flags & 1)
        state->chaserCount--;
    memset(entry, 0, sizeof(EnemyEntry));
}

void Begin__24HenchbotHighStakes_Death(HenchbotHighStakes_Death *self)
{
    Moby *moby = self->machine->moby;
    HenchbotState *state = moby->state;

    if (state->controllerIndex != 0xFF) {
        RemoveEnemy(state->controller, state->controllerIndex);
        state->controllerIndex = 0xFF;
        moby->flags &= ~0x10;
    }
    moby->flags |= 8;
}
