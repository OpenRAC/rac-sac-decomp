/* __14GBMidgeContent -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of a midge enemy: its state machine and the object
 * of every state it can be in.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/__18CasinoGuardContent.c.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct GBMidgeContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x18];
    StateMachine machine;                   /* 0x020 */
    State idle;                             /* 0x034 */
    char pad_40[0x4];
    State hackIdle;                         /* 0x044 */
    char pad_50[0x4];
    State teleport;                         /* 0x054 */
    State goToTarget;                       /* 0x060 */
    State attack;                           /* 0x06C */
    State goToIdle;                         /* 0x078 */
    char pad_84[0x8];
    int f8C;                                /* 0x08C */
} GBMidgeContent;

extern const char _vt$5State[];
extern const char _vt$12EnemyContent[];
extern const char _vt$8GBM_Idle[];
extern const char _vt$12GBM_HackIdle[];
extern const char _vt$12GBM_Teleport[];
extern const char _vt$14GBM_GoToTarget[];
extern const char _vt$10GBM_Attack[];
extern const char _vt$12GBM_GoToIdle[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

GBMidgeContent *__14GBMidgeContent(GBMidgeContent *self)
{
    self->vtbl = _vt$12EnemyContent;
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$8GBM_Idle);
    InitState(&self->hackIdle, _vt$12GBM_HackIdle);
    InitState(&self->teleport, _vt$12GBM_Teleport);
    InitState(&self->goToTarget, _vt$14GBM_GoToTarget);
    InitState(&self->attack, _vt$10GBM_Attack);
    InitState(&self->goToIdle, _vt$12GBM_GoToIdle);
    self->f8C = 0;
    return self;
}
