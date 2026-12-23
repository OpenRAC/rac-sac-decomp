/* __16PirateGunContent -- 376 bytes.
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

typedef struct PirateGunContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x34];
    StateMachine machine;                   /* 0x03C */
    char pad_50[0x4];
    State idle;                             /* 0x054 */
    char pad_60[0x4];
    State spawn;                            /* 0x064 */
    char pad_70[0x4];
    State getHit;                           /* 0x074 */
    char pad_80[0x8];
    State death;                            /* 0x088 */
    State reposition;                       /* 0x094 */
    char pad_A0[0x14];
    State fireGun;                          /* 0x0B4 */
    char pad_C0[0x8];
    State alert;                            /* 0x0C8 */
    char pad_D4[0x4];
    State wander;                           /* 0x0D8 */
    char pad_E4[0x14];
    State pop;                              /* 0x0F8 */
    State fly;                              /* 0x104 */
    State getOnScreen;                      /* 0x110 */
    char pad_11C[0x4];
    int field_120;                          /* 0x120 */
} PirateGunContent;

extern const char _vt$5State[];
extern const char _vt$12EnemyContent[];
extern const char _vt$10PirateIdle[];
extern const char _vt$11PirateSpawn[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$11PirateDeath[];
extern const char _vt$13PG_Reposition[];
extern const char _vt$7FireGun[];
extern const char _vt$11PirateAlert[];
extern const char _vt$12PirateWander[];
extern const char _vt$9PiratePop[];
extern const char _vt$9PirateFly[];
extern const char _vt$11GetOnScreen[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

PirateGunContent *__16PirateGunContent(PirateGunContent *self)
{
    self->vtbl = _vt$12EnemyContent;
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$10PirateIdle);
    InitState(&self->spawn, _vt$11PirateSpawn);
    InitState(&self->getHit, _vt$17ReallyBasicGetHit);
    InitState(&self->death, _vt$11PirateDeath);
    InitState(&self->reposition, _vt$13PG_Reposition);
    InitState(&self->fireGun, _vt$7FireGun);
    InitState(&self->alert, _vt$11PirateAlert);
    InitState(&self->wander, _vt$12PirateWander);
    InitState(&self->pop, _vt$9PiratePop);
    InitState(&self->fly, _vt$9PirateFly);
    InitState(&self->getOnScreen, _vt$11GetOnScreen);
    self->field_120 = 0;
    return self;
}
