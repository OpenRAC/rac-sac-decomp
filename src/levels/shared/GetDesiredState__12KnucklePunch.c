/* GetDesiredState__12KnucklePunch -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state after a knuckle punch: the next punch or the hold of the combo
 * while there is ammo, otherwise the default state once the punch has played far
 * enough. The ending without ammo is written out for both ways into it.
 */

typedef struct Moby Moby;

typedef struct State State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    int unk_0C;                     /* 0x0C */
    struct PLAYER *player;          /* 0x10 */
} StateMachine;

struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
};

typedef struct GadgetData {
    char pad_00[0x60];
    unsigned int ammo;              /* 0x60 */
} GadgetData;

typedef struct PLAYER {
    char pad_000[0x94];
    unsigned int buttons;           /* 0x094 */
    char pad_098[0x1C8];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x850];
    StateMachine bodyStates;        /* 0xAB4 */
    char pad_AC8[0x1FC];
    State knucklePunchBody;         /* 0xCC4 */
    char pad_CD0[0x1BC];
    State unk_E8C;                  /* 0xE8C */
} PLAYER;

typedef struct PunchConfig {
    char pad_00[0x5C];
    float cancelTime;               /* 0x5C */
} PunchConfig;

typedef struct KnucklePunch {
    State base;                     /* 0x00 */
    const PunchConfig *config;      /* 0x0C */
    State *nextPunch;               /* 0x10 */
    State *moveState;               /* 0x14 */
    char pad_18[8];
    State *holdState;               /* 0x20 */
} KnucklePunch;

extern State *GetDesiredState__5Punch(KnucklePunch *self);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__12KnucklePunch(KnucklePunch *self)
{
    State *next = GetDesiredState__5Punch(self);
    PLAYER *player = self->base.machine->player;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

    if (player->bodyStates.current != &player->knucklePunchBody)
        return &player->unk_E8C;

    if (self->nextPunch != 0 && self->nextPunch == next) {
        if (GADGET_GetData__FUi(14)->ammo == 0) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1))
                return GetDesiredStateDefault__12StateMachine(self->base.machine);
            if (time >= self->config->cancelTime) {
                State *state = GetDesiredStateDefault__12StateMachine(self->base.machine);

                if (state != self->moveState)
                    return state;
            }
            return &self->base;
        }
    } else if (self->holdState != 0 && time >= 16.0f / 30.0f && next != self->moveState) {
        if (GADGET_GetData__FUi(14)->ammo == 0) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1))
                return GetDesiredStateDefault__12StateMachine(self->base.machine);
            if (time >= self->config->cancelTime) {
                State *state = GetDesiredStateDefault__12StateMachine(self->base.machine);

                if (state != self->moveState)
                    return state;
            }
            return &self->base;
        }
        if (player->buttons & 0x40)
            return self->holdState;
    }
    return next;
}
