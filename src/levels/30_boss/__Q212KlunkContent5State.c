/* __Q212KlunkContent5State -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the states Klunk can be in, then the state machine that runs them.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/__18CasinoGuardContent.c.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of its owner; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct KlunkStates {
    State mounted;                          /* 0x00 */
    State jumpToSuit;                       /* 0x0C */
    State takeDownAttempt;                  /* 0x18 */
    State takeDownSuccess;                  /* 0x24 */
    State takeDownFail;                     /* 0x30 */
    State takeDownClankFail;                /* 0x3C */
    State fightIntro;                       /* 0x48 */
    State suitDeactivateScene;              /* 0x54 */
    StateMachine machine;                   /* 0x60 */
} KlunkStates;

extern const char _vt$5State[];
extern const char _vt$7Mounted[];
extern const char _vt$10JumpToSuit[];
extern const char _vt$15TakeDownAttempt[];
extern const char _vt$15TakeDownSuccess[];
extern const char _vt$12TakeDownFail[];
extern const char _vt$17TakeDownClankFail[];
extern const char _vt$10FightIntro[];
extern const char _vt$19SuitDeactivateScene[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

KlunkStates *__Q212KlunkContent5State(KlunkStates *self)
{
    InitState(&self->mounted, _vt$7Mounted);
    InitState(&self->jumpToSuit, _vt$10JumpToSuit);
    InitState(&self->takeDownAttempt, _vt$15TakeDownAttempt);
    InitState(&self->takeDownSuccess, _vt$15TakeDownSuccess);
    InitState(&self->takeDownFail, _vt$12TakeDownFail);
    InitState(&self->takeDownClankFail, _vt$17TakeDownClankFail);
    InitState(&self->fightIntro, _vt$10FightIntro);
    InitState(&self->suitDeactivateScene, _vt$19SuitDeactivateScene);
    __12StateMachine(&self->machine);
    return self;
}
