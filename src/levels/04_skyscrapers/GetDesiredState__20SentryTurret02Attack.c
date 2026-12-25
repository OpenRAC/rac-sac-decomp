/* GetDesiredState__20SentryTurret02Attack -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the attacking turret to its waiting state when the player has left the
 * turret's trigger; otherwise the projectile attack decides.
 */

typedef struct Trigger Trigger;

typedef struct {
    char pad_00[0x2A4];
    int targetIndex; /* 0x2A4 */
} PLAYER;

typedef struct {
    Trigger *trigger; /* 0x00 */
} SentryTurret02Params;

typedef struct {
    char pad_00[0x4C];
    char wait_state[0x18]; /* 0x4C */
} SentryTurret02Content;

typedef struct {
    char pad_00[0x54];
    SentryTurret02Params *params;   /* 0x54 */
    SentryTurret02Content *content; /* 0x58 */
} Moby;

typedef struct {
    int unk_00;
    void *current; /* 0x04 */
    char pad_08[8];
    Moby *moby;    /* 0x10 */
} StateMachine;

typedef struct {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} SentryTurret02Attack;

extern PLAYER *g_pActivePlayer;

extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int index, const Trigger *trigger);
extern void *GetDesiredState__19BasicFireProjectile(void *self);

void *GetDesiredState__20SentryTurret02Attack(SentryTurret02Attack *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    SentryTurret02Params *params = moby->params;
    SentryTurret02Content *content = moby->content;

    if (machine->current == self && !ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(g_pActivePlayer->targetIndex, params->trigger))
        return content->wait_state;
    return GetDesiredState__19BasicFireProjectile(self);
}
