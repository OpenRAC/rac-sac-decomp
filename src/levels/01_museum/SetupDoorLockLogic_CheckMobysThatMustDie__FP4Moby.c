/* SetupDoorLockLogic_CheckMobysThatMustDie__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notes which of the listed targets are no longer alive, and tells whether all are gone.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    struct Trigger *trigger;        /* 0x00 */
} TriggerLink;

typedef struct DoorLockParams {
    TriggerLink trigger;            /* 0x00 */
    MobyLink key;                   /* 0x04 */
    unsigned char keyMode;          /* 0x08 */
    MobyLink targets;               /* 0x0C */
    MobyLink wave;                  /* 0x10 */
    MobyLink firstDoor;             /* 0x14 */
    MobyLink secondDoor;            /* 0x18 */
} DoorLockParams;

typedef struct DoorLockState {
    int waveStarted : 1;            /* 0x00 */
    int targetsDead : 1;
    unsigned int deadMask;          /* 0x04 */
} DoorLockState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    DoorLockState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

static __inline__ MobyLink *LinkAt(const Moby *list, int index)
{
    MobyLink *links = list->params;

    return &links[index];
}

int SetupDoorLockLogic_CheckMobysThatMustDie__FP4Moby(Moby *self)
{
    DoorLockParams *params = self->params;
    DoorLockState *state = self->state;
    Moby *list = params->targets.moby;
    int count = list->mode;             /* a list keeps its length here */
    int i;

    for (i = 0; i < count; i++) {
        Moby *target = LinkAt(list, i)->moby;

        if ((target->flags & 7) != 1)
            state->deadMask |= 1 << i;
    }
    return state->deadMask == (1 << count) - 1;
}
