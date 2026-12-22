/* __17RobotNinjaContent -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of an enemy: its state machine and the object of
 * every state it can be in.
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

typedef struct RobotNinjaContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x18];
    StateMachine machine;                   /* 0x020 */
    char pad_34[0x30];
    State alertIdle;                        /* 0x064 */
    char pad_70[0xC];
    State ninjaSpar;                        /* 0x07C */
    char pad_88[0x14];
    State alertPatrol;                      /* 0x09C */
    char pad_A8[0x1C];
    State ninjaGoToTarget;                  /* 0x0C4 */
    char pad_D0[0x18];
    State ninjaAttack;                      /* 0x0E8 */
    char pad_F4[0xC];
    State ninjaEnterSkylight;               /* 0x100 */
    State ninjaDefend;                      /* 0x10C */
    State alertGetHit;                      /* 0x118 */
    char pad_124[0x10];
    State ninjaClimbRoof;                   /* 0x134 */
    char pad_140[0xC];
    State ninjaSuspicious;                  /* 0x14C */
    char pad_158[0x18];
    State ninjaDeath;                       /* 0x170 */
    char pad_17C[0x10];
    State ninjaVanish;                      /* 0x18C */
    char pad_198[0x8];
    State ninjaAppear;                      /* 0x1A0 */
    char pad_1AC[0x8];
    State ninjaReset;                       /* 0x1B4 */
    char pad_1C0[0x10];
    State ninjaWander;                      /* 0x1D0 */
    char pad_1DC[0xC];
    State ninjaDestroy;                     /* 0x1E8 */
    State tangleVineTrap;                   /* 0x1F4 */
    char pad_200[0x8];
    State ninjaSleep;                       /* 0x208 */
    char pad_214[0xC];
    State ninjaHideIdle;                    /* 0x220 */
    char pad_22C[0x1C];
    State ninjaTakdown;                     /* 0x248 */
    char pad_254[0x18];
    State hypnotized;                       /* 0x26C */
    char pad_278[0xC];
    State ninjaBigKnockback;                /* 0x284 */
    char pad_290[0x44];
    int f2D4;                               /* 0x2D4 */
} RobotNinjaContent;

extern const char _vt$5State[];
extern const char _vt$17RobotNinjaContent[];
extern const char _vt$9AlertIdle[];
extern const char _vt$9NinjaSpar[];
extern const char _vt$11AlertPatrol[];
extern const char _vt$15NinjaGoToTarget[];
extern const char _vt$11NinjaAttack[];
extern const char _vt$18NinjaEnterSkylight[];
extern const char _vt$11NinjaDefend[];
extern const char _vt$11AlertGetHit[];
extern const char _vt$14NinjaClimbRoof[];
extern const char _vt$15NinjaSuspicious[];
extern const char _vt$10NinjaDeath[];
extern const char _vt$11NinjaVanish[];
extern const char _vt$11NinjaAppear[];
extern const char _vt$10NinjaReset[];
extern const char _vt$11NinjaWander[];
extern const char _vt$12NinjaDestroy[];
extern const char _vt$14TangleVineTrap[];
extern const char _vt$10NinjaSleep[];
extern const char _vt$13NinjaHideIdle[];
extern const char _vt$12NinjaTakdown[];
extern const char _vt$10Hypnotized[];
extern const char _vt$17NinjaBigKnockback[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

RobotNinjaContent *__17RobotNinjaContent(RobotNinjaContent *self)
{
    self->vtbl = _vt$17RobotNinjaContent;
    __12StateMachine(&self->machine);
    InitState(&self->alertIdle, _vt$9AlertIdle);
    InitState(&self->ninjaSpar, _vt$9NinjaSpar);
    InitState(&self->alertPatrol, _vt$11AlertPatrol);
    InitState(&self->ninjaGoToTarget, _vt$15NinjaGoToTarget);
    InitState(&self->ninjaAttack, _vt$11NinjaAttack);
    InitState(&self->ninjaEnterSkylight, _vt$18NinjaEnterSkylight);
    InitState(&self->ninjaDefend, _vt$11NinjaDefend);
    InitState(&self->alertGetHit, _vt$11AlertGetHit);
    InitState(&self->ninjaClimbRoof, _vt$14NinjaClimbRoof);
    InitState(&self->ninjaSuspicious, _vt$15NinjaSuspicious);
    InitState(&self->ninjaDeath, _vt$10NinjaDeath);
    InitState(&self->ninjaVanish, _vt$11NinjaVanish);
    InitState(&self->ninjaAppear, _vt$11NinjaAppear);
    InitState(&self->ninjaReset, _vt$10NinjaReset);
    InitState(&self->ninjaWander, _vt$11NinjaWander);
    InitState(&self->ninjaDestroy, _vt$12NinjaDestroy);
    InitState(&self->tangleVineTrap, _vt$14TangleVineTrap);
    InitState(&self->ninjaSleep, _vt$10NinjaSleep);
    InitState(&self->ninjaHideIdle, _vt$13NinjaHideIdle);
    InitState(&self->ninjaTakdown, _vt$12NinjaTakdown);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->ninjaBigKnockback, _vt$17NinjaBigKnockback);
    self->f2D4 = 0;
    return self;
}
