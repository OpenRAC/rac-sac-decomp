/* __Q218RoboRatchetContent5State -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the robot boss: the object of every state it
 * can be in and its state machine.
 * Adapted from rac-sac-decomp src/levels/13_casino/__18CasinoGuardContent.c.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct RoboRatchetContentState {
    State gadgetbotAttack;                  /* 0x00 */
    State crossbowAttack;                   /* 0x0C */
    State roboRatchetWait;                  /* 0x18 */
    State roboJumpFromChamber;              /* 0x24 */
    State roboRatchetSuitWait;              /* 0x30 */
    StateMachine machine;                   /* 0x3C */
} RoboRatchetContentState;

extern const char _vt$5State[];
extern const char _vt$15GadgetbotAttack[];
extern const char _vt$14CrossbowAttack[];
extern const char _vt$15RoboRatchetWait[];
extern const char _vt$19RoboJumpFromChamber[];
extern const char _vt$19RoboRatchetSuitWait[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

RoboRatchetContentState *__Q218RoboRatchetContent5State(RoboRatchetContentState *self)
{
    InitState(&self->gadgetbotAttack, _vt$15GadgetbotAttack);
    InitState(&self->crossbowAttack, _vt$14CrossbowAttack);
    InitState(&self->roboRatchetWait, _vt$15RoboRatchetWait);
    InitState(&self->roboJumpFromChamber, _vt$19RoboJumpFromChamber);
    InitState(&self->roboRatchetSuitWait, _vt$19RoboRatchetSuitWait);
    __12StateMachine(&self->machine);
    return self;
}
