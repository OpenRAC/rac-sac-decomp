/* SetupDoorLockLogic_Update__FP4Mobyf -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Locks the doors behind the player and starts the wave of enemies; once every target is
 * gone, opens the doors again and removes itself.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
} PLAYER;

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
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    DoorLockState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern PLAYER *g_pActivePlayer;

extern int SetupDoorLockLogic_CheckMobysThatMustDie__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger,
                                                        const VEC3 *point);
extern void EnemyWave_Start__FP4Mobyb(Moby *wave, int flag);

static __inline__ void StartWave(Moby *self)
{
    DoorLockState *state = self->state;
    DoorLockParams *params = self->params;

    state->waveStarted = 1;
    EnemyWave_Start__FP4Mobyb(params->wave.moby, 0);
}

void SetupDoorLockLogic_Update__FP4Mobyf(Moby *self, float dt)
{
    DoorLockState *state = self->state;
    DoorLockParams *params = self->params;

    if (state->targetsDead == 0)
        state->targetsDead = SetupDoorLockLogic_CheckMobysThatMustDie__FP4Moby(self);
    switch (self->mode) {
    case 0:
        if ((params->key.moby->flags & 7) != 1 || params->key.moby->mode == params->keyMode)
            self->mode = 1;
        break;
    case 1:
        if (state->targetsDead != 0) {
            params->firstDoor.moby->mode = 1;
            if (params->secondDoor.moby != 0)
                params->secondDoor.moby->mode = 1;
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger.trigger,
                                                                &g_pActivePlayer->position)) {
            Moby *first = params->firstDoor.moby;
            Moby *second = params->secondDoor.moby;
            int firstLocked = first->mode == 0;

            if (!firstLocked && first->phase == 0) {
                first->mode = 0;
                firstLocked = 1;
            }
            if (second != 0) {
                int secondLocked = second->mode == 0;

                if (!secondLocked && second->phase == 0) {
                    second->mode = 0;
                    secondLocked = 1;
                }
                if (!state->waveStarted && firstLocked && secondLocked)
                    StartWave(self);
            } else if (firstLocked && !state->waveStarted) {
                StartWave(self);
            }
        }
        break;
    }
}
