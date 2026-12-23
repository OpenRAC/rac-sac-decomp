/* CanActivate__12ChuuninReset -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The state can run once the player has left the trigger area.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ChuuninParams {
    char pad_00[0x10];
    struct Trigger *trigger;                /* 0x10 */
    char pad_14[0x28];
    struct Trigger *resetTrigger;           /* 0x3C */
} ChuuninParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    ChuuninParams *params;               /* 0x54 */
    void *state;                         /* 0x58 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    struct State *current;                  /* 0x04 */
    struct State *previous;                 /* 0x08 */
    int *owner;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetId;                  /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int target, const struct Trigger *trigger);

/* The reset trigger, or the general one when there is none. */
static __inline__ int IsPlayerInside(const ChuuninParams *params)
{
    const struct Trigger *trigger = params->resetTrigger;

    if (trigger == 0) trigger = params->trigger;
    return ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(g_pActivePlayer->targetId, trigger);
}

unsigned char CanActivate__12ChuuninReset(State *self)
{
    return IsPlayerInside(self->machine->moby->params) ^ 1;
}
