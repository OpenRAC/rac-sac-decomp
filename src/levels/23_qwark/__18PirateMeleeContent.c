/* __18PirateMeleeContent -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of an enemy: its state machine and the object of
 * every state it can be in.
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

typedef struct PirateMeleeContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x34];
    StateMachine machine;                   /* 0x03C */
    char pad_50[0x4];
    State idle;                             /* 0x054 */
    char pad_60[0x4];
    State spawn;                            /* 0x064 */
    char pad_70[0x4];
    State goToTarget;                       /* 0x074 */
    char pad_80[0x14];
    State melee;                            /* 0x094 */
    char pad_A0[0xC];
    State getHit;                           /* 0x0AC */
    char pad_B8[0x8];
    State death;                            /* 0x0C0 */
    State alert;                            /* 0x0CC */
    char pad_D8[0x4];
    State wander;                           /* 0x0DC */
    char pad_E8[0x14];
    State pop;                              /* 0x0FC */
    State fly;                              /* 0x108 */
    int field_114;                          /* 0x114 */
} PirateMeleeContent;

extern const char _vt$5State[];
extern const char _vt$12EnemyContent[];
extern const char _vt$10PirateIdle[];
extern const char _vt$11PirateSpawn[];
extern const char _vt$16PirateGoToTarget[];
extern const char _vt$16ConditionalMelee[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$11PirateDeath[];
extern const char _vt$11PirateAlert[];
extern const char _vt$12PirateWander[];
extern const char _vt$9PiratePop[];
extern const char _vt$9PirateFly[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

PirateMeleeContent *__18PirateMeleeContent(PirateMeleeContent *self)
{
    self->vtbl = _vt$12EnemyContent;
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$10PirateIdle);
    InitState(&self->spawn, _vt$11PirateSpawn);
    InitState(&self->goToTarget, _vt$16PirateGoToTarget);
    InitState(&self->melee, _vt$16ConditionalMelee);
    InitState(&self->getHit, _vt$17ReallyBasicGetHit);
    InitState(&self->death, _vt$11PirateDeath);
    InitState(&self->alert, _vt$11PirateAlert);
    InitState(&self->wander, _vt$12PirateWander);
    InitState(&self->pop, _vt$9PiratePop);
    InitState(&self->fly, _vt$9PirateFly);
    self->field_114 = 0;
    return self;
}
