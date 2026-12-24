/* CanActivate__27HenchbotGondola_GondolaJump -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a henchbot stands on a gondola other than the one the player is on.
 */

typedef struct Moby Moby;

typedef struct HenchbotState {
    char pad_00[0x20];
    Moby *controller;               /* 0x20 */
    char pad_24[0x70];
    Moby *gondola;                  /* 0x94 */
} HenchbotState;

struct Moby {
    char pad_00[0x58];
    HenchbotState *state;           /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_GondolaJump {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_GondolaJump;

typedef struct Bool {
    unsigned char value;
} Bool;

extern Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(Moby *controller);

static __inline__ Bool IsOther(const Moby *a, const Moby *b)
{
    Bool result;

    result.value = a != b;
    return result;
}

int CanActivate__27HenchbotGondola_GondolaJump(HenchbotGondola_GondolaJump *self)
{
    HenchbotState *state = self->machine->moby->state;
    Moby *playerGondola = Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(state->controller);
    Bool canJump;

    canJump.value = 0;
    if (state->gondola != 0) {
        canJump = IsOther(state->gondola, playerGondola);
    }
    return canJump.value;
}
