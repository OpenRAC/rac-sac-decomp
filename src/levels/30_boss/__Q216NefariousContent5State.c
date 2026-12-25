/* __Q216NefariousContent5State -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the boss: its state machine and the object of every
 * state it can be in. In every state after the first, the vtable of the base class is
 * stored and then overwritten with the vtable of the state itself.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of the boss; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct NefariousStates {
    State bombAttack;                       /* 0x00 */
    State laserSweep;                       /* 0x0C */
    State wait;                             /* 0x18 */
    State suitWait;                         /* 0x24 */
    StateMachine machine;                   /* 0x30 */
    State jumpFromChamber;                  /* 0x44 */
} NefariousStates;

extern const char _vt$5State[];
extern const char _vt$10BombAttack[];
extern const char _vt$10LaserSweep[];
extern const char _vt$13NefariousWait[];
extern const char _vt$17NefariousSuitWait[];
extern const char _vt$18NefJumpFromChamber[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

NefariousStates *__Q216NefariousContent5State(NefariousStates *self)
{
    InitState(&self->bombAttack, _vt$10BombAttack);
    InitState(&self->laserSweep, _vt$10LaserSweep);
    InitState(&self->wait, _vt$13NefariousWait);
    InitState(&self->suitWait, _vt$17NefariousSuitWait);
    __12StateMachine(&self->machine);
    InitState(&self->jumpFromChamber, _vt$18NefJumpFromChamber);
    return self;
}
