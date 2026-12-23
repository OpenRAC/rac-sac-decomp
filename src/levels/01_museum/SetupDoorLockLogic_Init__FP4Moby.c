/* SetupDoorLockLogic_Init__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a door lock and resets it. Without a wave of enemies the wave
 * counts as started.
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

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int SetupDoorLockLogic_Init__FP4Moby(Moby *self)
{
    DoorLockParams *params = self->params;
    DoorLockState *state = self->state;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger))
        return 0;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->key, 0))
        return 0;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->targets, 0))
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0);
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->firstDoor, 0))
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->secondDoor, 0);
    self->mode = 0;
    state->waveStarted = params->wave.moby == 0;
    state->targetsDead = 0;
    state->deadMask = 0;
    return 1;
}
