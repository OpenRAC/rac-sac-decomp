/* __19ExpatGondolaContent -- 580 bytes.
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

typedef struct Quat {
    float x, y, z, w;
} Quat;

typedef struct ExpatGondolaContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x20];
    StateMachine machine;                   /* 0x028 */
    char pad_3C[0x80];
    Quat rotation;                          /* 0x0BC */
    char pad_CC[0x10];
    Quat rotation2;                         /* 0x0DC */
    char pad_EC[0x68];
    State expatGondolaIdle;                 /* 0x154 */
    State expatGondolaReposition;           /* 0x160 */
    char pad_16C[0x4];
    State expatGondolaTurnToTarget;         /* 0x170 */
    char pad_17C[0x8];
    State expatGondolaFire;                 /* 0x184 */
    char pad_190[0x8];
    State expatGondolaWaitOnGondola;        /* 0x198 */
    State expatGondolaOnCarrier;            /* 0x1A4 */
    State expatGondolaGondolaJump;          /* 0x1B0 */
    char pad_1BC[0x24];
    State expatGondolaChargeShot;           /* 0x1E0 */
    char pad_1EC[0x4];
    State basicGetHit;                      /* 0x1F0 */
    char pad_1FC[0xC];
    State basicGetHit2;                     /* 0x208 */
    char pad_214[0xC];
    State expatGondolaKnuckesKnockback;     /* 0x220 */
    char pad_22C[0x30];
    State expatGondolaDeath;                /* 0x25C */
    char pad_268[0x4];
    State expatGondolaMelee;                /* 0x26C */
    char pad_278[0xC];
    State expatGondolaBackAway;             /* 0x284 */
    char pad_290[0x8];
    State expatGondolaChase;                /* 0x298 */
    char pad_2A4[0x18];
    State tangleVineTrap;                   /* 0x2BC */
    char pad_2C8[0x8];
    int f2D0;                               /* 0x2D0 */
} ExpatGondolaContent;

extern const char _vt$5State[];
extern const char _vt$19ExpatGondolaContent[];
extern const char _vt$17ExpatGondola_Idle[];
extern const char _vt$23ExpatGondola_Reposition[];
extern const char _vt$25ExpatGondola_TurnToTarget[];
extern const char _vt$17ExpatGondola_Fire[];
extern const char _vt$26ExpatGondola_WaitOnGondola[];
extern const char _vt$22ExpatGondola_OnCarrier[];
extern const char _vt$24ExpatGondola_GondolaJump[];
extern const char _vt$23ExpatGondola_ChargeShot[];
extern const char _vt$11BasicGetHit[];
extern const char _vt$29ExpatGondola_KnuckesKnockback[];
extern const char _vt$18ExpatGondola_Death[];
extern const char _vt$18ExpatGondola_Melee[];
extern const char _vt$21ExpatGondola_BackAway[];
extern const char _vt$18ExpatGondola_Chase[];
extern const char _vt$14TangleVineTrap[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

static __inline__ void InitQuat(Quat *self)
{
    self->x = 0.0f;
    self->y = 0.0f;
    self->z = 0.0f;
    self->w = 1.0f;
}

ExpatGondolaContent *__19ExpatGondolaContent(ExpatGondolaContent *self)
{
    self->vtbl = _vt$19ExpatGondolaContent;
    __12StateMachine(&self->machine);
    InitQuat(&self->rotation);
    InitQuat(&self->rotation2);
    InitState(&self->expatGondolaIdle, _vt$17ExpatGondola_Idle);
    InitState(&self->expatGondolaReposition, _vt$23ExpatGondola_Reposition);
    InitState(&self->expatGondolaTurnToTarget, _vt$25ExpatGondola_TurnToTarget);
    InitState(&self->expatGondolaFire, _vt$17ExpatGondola_Fire);
    InitState(&self->expatGondolaWaitOnGondola, _vt$26ExpatGondola_WaitOnGondola);
    InitState(&self->expatGondolaOnCarrier, _vt$22ExpatGondola_OnCarrier);
    InitState(&self->expatGondolaGondolaJump, _vt$24ExpatGondola_GondolaJump);
    InitState(&self->expatGondolaChargeShot, _vt$23ExpatGondola_ChargeShot);
    InitState(&self->basicGetHit, _vt$11BasicGetHit);
    InitState(&self->basicGetHit2, _vt$11BasicGetHit);
    InitState(&self->expatGondolaKnuckesKnockback, _vt$29ExpatGondola_KnuckesKnockback);
    InitState(&self->expatGondolaDeath, _vt$18ExpatGondola_Death);
    InitState(&self->expatGondolaMelee, _vt$18ExpatGondola_Melee);
    InitState(&self->expatGondolaBackAway, _vt$21ExpatGondola_BackAway);
    InitState(&self->expatGondolaChase, _vt$18ExpatGondola_Chase);
    InitState(&self->tangleVineTrap, _vt$14TangleVineTrap);
    self->f2D0 = 0;
    return self;
}
