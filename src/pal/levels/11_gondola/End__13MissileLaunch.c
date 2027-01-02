/* End__13MissileLaunch -- 132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Records the finished missile launch in the owner's state and sets the delay and the
 * cooldown of the next attack for the current play mode.
 */

typedef struct ThrowerState {
    char pad_00[0x24];
    struct MissileLaunch *lastAttack;    /* 0x24 */
    char pad_28[0x1C];
    int delay;                      /* 0x44 */
    int cooldown;                   /* 0x48 */
} ThrowerState;

typedef struct Moby {
    char pad_00[0x58];
    ThrowerState *state;            /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct MissileLaunch {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} MissileLaunch;

/* Attack timing, one entry for normal play and one for replay mode. */
typedef struct AttackTiming {
    char pad_00[0x10];
    int hatDelay;                   /* 0x10 */
    int hatCooldown;                /* 0x14 */
    int missileDelay;               /* 0x18 */
    int missileCooldown;            /* 0x1C */
    char pad_20[8];
} AttackTiming;

extern AttackTiming D_L11_002C5C70[];
extern int D_L11_00284EAC;

extern int GLOBALVARS_IsInReplayMode__Fv(void);

void End__13MissileLaunch(MissileLaunch *self)
{
    ThrowerState *state = self->machine->moby->state;

    state->lastAttack = self;
    state->cooldown = D_L11_002C5C70[GLOBALVARS_IsInReplayMode__Fv()].missileCooldown
                      + D_L11_00284EAC * 25;
    state->delay = D_L11_002C5C70[GLOBALVARS_IsInReplayMode__Fv()].missileDelay;
}
