/* __Q219KlunkKingpinContent5State -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the kingpin boss: the object of every state it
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

typedef struct KlunkKingpinContentState {
    State windFireAttack;                   /* 0x00 */
    State pimpCaneAttack;                   /* 0x0C */
    State wait;                             /* 0x18 */
    State jumpFromChamber;                  /* 0x24 */
    State suitWait;                         /* 0x30 */
    StateMachine machine;                   /* 0x3C */
} KlunkKingpinContentState;

extern const char _vt$5State[];
extern const char _vt$14WindFireAttack[];
extern const char _vt$14PimpCaneAttack[];
extern const char _vt$4Wait[];
extern const char _vt$15JumpFromChamber[];
extern const char _vt$8SuitWait[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

KlunkKingpinContentState *__Q219KlunkKingpinContent5State(KlunkKingpinContentState *self)
{
    InitState(&self->windFireAttack, _vt$14WindFireAttack);
    InitState(&self->pimpCaneAttack, _vt$14PimpCaneAttack);
    InitState(&self->wait, _vt$4Wait);
    InitState(&self->jumpFromChamber, _vt$15JumpFromChamber);
    InitState(&self->suitWait, _vt$8SuitWait);
    __12StateMachine(&self->machine);
    return self;
}
