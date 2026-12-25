/* GetDesiredState__18SentryTurret02Wait -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Wakes the turret and moves to the next state when the target of the player is
 * inside the trigger; otherwise waits while the second link of its parameters is
 * set, or follows the base play animation.
 */

typedef struct SentryTurret02Params {
    void *trigger;              /* 0x00 */
    struct Moby *moby_04;       /* 0x04 */
} SentryTurret02Params;

typedef struct Moby {
    char pad_00[0x54];
    SentryTurret02Params *params; /* 0x54 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex;   /* 0x2A4 */
} PLAYER;

typedef struct Machine {
    char pad_00[0x10];
    struct Moby *moby;          /* 0x10 */
} Machine;

typedef struct SentryTurret02Wait {
    int unk_00;
    Machine *machine;           /* 0x04 */
    char pad_08[0xC];
    void *nextState;            /* 0x14 */
} SentryTurret02Wait;

extern PLAYER *g_pActivePlayer;
extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int index, const void *trigger);
extern void SentryTurret02_Activate__FP4Moby(Moby *moby);
extern void *GetDesiredState__13BasicPlayAnim(void *self);

void *GetDesiredState__18SentryTurret02Wait(SentryTurret02Wait *self)
{
    Moby *moby = self->machine->moby;
    SentryTurret02Params *params = moby->params;

    if (ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(g_pActivePlayer->targetIndex, params->trigger)) {
        SentryTurret02_Activate__FP4Moby(moby);
        return self->nextState;
    }
    if (params->moby_04 != 0)
        return self;
    return GetDesiredState__13BasicPlayAnim(self);
}
