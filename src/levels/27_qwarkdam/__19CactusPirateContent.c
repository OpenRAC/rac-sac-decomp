/* __19CactusPirateContent -- 320 bytes.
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

typedef struct CactusPirateContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x1C];
    StateMachine machine;                   /* 0x024 */
    State enter;                            /* 0x038 */
    State chase;                            /* 0x044 */
    char pad_50[0x4];
    State getHit;                           /* 0x054 */
    char pad_60[0x8];
    State shootWall;                        /* 0x068 */
    char pad_74[0x4];
    State shootTarget;                      /* 0x078 */
    char pad_84[0x8];
    State grow;                             /* 0x08C */
    char pad_98[0x8];
    State dial;                             /* 0x0A0 */
    State knockback;                        /* 0x0AC */
    char pad_B8[0x3C];
    State charge;                           /* 0x0F4 */
    char pad_100[0x20];
    int field_120;                          /* 0x120 */
} CactusPirateContent;

extern const char _vt$5State[];
extern const char _vt$19CactusPirateContent[];
extern const char _vt$7CPEnter[];
extern const char _vt$7CPChase[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$11CPShootWall[];
extern const char _vt$13CPShootTarget[];
extern const char _vt$6CPGrow[];
extern const char _vt$6CPDial[];
extern const char _vt$11CPKnockback[];
extern const char _vt$8CPCharge[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

CactusPirateContent *__19CactusPirateContent(CactusPirateContent *self)
{
    self->vtbl = _vt$19CactusPirateContent;
    __12StateMachine(&self->machine);
    InitState(&self->enter, _vt$7CPEnter);
    InitState(&self->chase, _vt$7CPChase);
    InitState(&self->getHit, _vt$17ReallyBasicGetHit);
    InitState(&self->shootWall, _vt$11CPShootWall);
    InitState(&self->shootTarget, _vt$13CPShootTarget);
    InitState(&self->grow, _vt$6CPGrow);
    InitState(&self->dial, _vt$6CPDial);
    InitState(&self->knockback, _vt$11CPKnockback);
    InitState(&self->charge, _vt$8CPCharge);
    self->field_120 = 0;
    return self;
}
