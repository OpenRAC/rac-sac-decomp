/* Begin__11PirateDeath -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death animation and gives back the slot that the pirate holds in
 * its spawner.
 */

typedef struct Moby Moby;

typedef struct SpawnSlot {
    char pad_00[0x1A];
    unsigned short active : 1; /* 0x1A */
    char pad_1C[4];
} SpawnSlot;

typedef struct SpawnerState {
    SpawnSlot slots[12]; /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive; /* 0x194 */
} SpawnerState;

typedef struct Spawner {
    char pad_00[0x58];
    SpawnerState *state; /* 0x58 */
} Spawner;

typedef struct PirateState {
    char pad_00[0x30];
    Spawner *spawner; /* 0x30 */
    char pad_34[4];
    int slot; /* 0x38 */
} PirateState;

struct Moby {
    char pad_00[0x58];
    PirateState *state; /* 0x58 */
    char pad_5C[8];
    int flags; /* 0x64 */
};

typedef struct PirateDeathContext {
    char explosion[0x28];   /* 0x00 */
    unsigned char exploded; /* 0x28 */
} PirateDeathContext;

typedef struct StateMachine {
    char pad_00[0xC];
    PirateDeathContext *context; /* 0x0C */
    Moby *moby;                  /* 0x10 */
} StateMachine;

typedef struct PirateDeath {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} PirateDeath;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void ReleaseSlot(SpawnerState *spawner, int index)
{
    SpawnSlot *slot = &spawner->slots[index];

    if (slot->active) {
        spawner->numActive--;
    }
    memset(slot, 0, sizeof(SpawnSlot));
}

void Begin__11PirateDeath(PirateDeath *self)
{
    Moby *moby = self->machine->moby;
    PirateDeathContext *context = self->machine->context;
    PirateState *state = moby->state;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    moby->flags |= 8;
    context->exploded = 0;
    if (state->slot != 0xFF) {
        ReleaseSlot(state->spawner->state, state->slot);
        state->slot = 0xFF;
        moby->flags &= ~0x10;
    }
}
