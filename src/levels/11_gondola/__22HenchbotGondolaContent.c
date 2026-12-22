/* __22HenchbotGondolaContent -- 452 bytes.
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

typedef struct HenchbotGondolaContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x24];
    StateMachine machine;                   /* 0x02C */
    char pad_40[0xB8];
    State henchbotGondolaIdle;              /* 0x0F8 */
    State henchbotGondolaGoToTarget;        /* 0x104 */
    char pad_110[0x24];
    State henchbotGondolaTurn;              /* 0x134 */
    char pad_140[0x14];
    State henchbotGondolaChargeAttack;      /* 0x154 */
    State henchbotGondolaBite;              /* 0x160 */
    char pad_16C[0xC];
    State henchbotGondolaWaitOnGondola;     /* 0x178 */
    State henchbotGondolaOnCarrier;         /* 0x184 */
    State henchbotGondolaGondolaJump;       /* 0x190 */
    State basicGetHit;                      /* 0x19C */
    char pad_1A8[0xC];
    State basicGetHit2;                     /* 0x1B4 */
    char pad_1C0[0xC];
    State henchbotGondolaKnucklesKnockback; /* 0x1CC */
    char pad_1D8[0x30];
    State henchbotStuck;                    /* 0x208 */
    char pad_214[0x10];
    State henchbotGondolaDeath;             /* 0x224 */
    State tangleVineTrap;                   /* 0x230 */
    char pad_23C[0x8];
    int f244;                               /* 0x244 */
} HenchbotGondolaContent;

extern const char _vt$5State[];
extern const char _vt$22HenchbotGondolaContent[];
extern const char _vt$20HenchbotGondola_Idle[];
extern const char _vt$26HenchbotGondola_GoToTarget[];
extern const char _vt$20HenchbotGondola_Turn[];
extern const char _vt$28HenchbotGondola_ChargeAttack[];
extern const char _vt$20HenchbotGondola_Bite[];
extern const char _vt$29HenchbotGondola_WaitOnGondola[];
extern const char _vt$25HenchbotGondola_OnCarrier[];
extern const char _vt$27HenchbotGondola_GondolaJump[];
extern const char _vt$11BasicGetHit[];
extern const char _vt$33HenchbotGondola_KnucklesKnockback[];
extern const char _vt$13HenchbotStuck[];
extern const char _vt$21HenchbotGondola_Death[];
extern const char _vt$14TangleVineTrap[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

HenchbotGondolaContent *__22HenchbotGondolaContent(HenchbotGondolaContent *self)
{
    self->vtbl = _vt$22HenchbotGondolaContent;
    __12StateMachine(&self->machine);
    InitState(&self->henchbotGondolaIdle, _vt$20HenchbotGondola_Idle);
    InitState(&self->henchbotGondolaGoToTarget, _vt$26HenchbotGondola_GoToTarget);
    InitState(&self->henchbotGondolaTurn, _vt$20HenchbotGondola_Turn);
    InitState(&self->henchbotGondolaChargeAttack, _vt$28HenchbotGondola_ChargeAttack);
    InitState(&self->henchbotGondolaBite, _vt$20HenchbotGondola_Bite);
    InitState(&self->henchbotGondolaWaitOnGondola, _vt$29HenchbotGondola_WaitOnGondola);
    InitState(&self->henchbotGondolaOnCarrier, _vt$25HenchbotGondola_OnCarrier);
    InitState(&self->henchbotGondolaGondolaJump, _vt$27HenchbotGondola_GondolaJump);
    InitState(&self->basicGetHit, _vt$11BasicGetHit);
    InitState(&self->basicGetHit2, _vt$11BasicGetHit);
    InitState(&self->henchbotGondolaKnucklesKnockback, _vt$33HenchbotGondola_KnucklesKnockback);
    InitState(&self->henchbotStuck, _vt$13HenchbotStuck);
    InitState(&self->henchbotGondolaDeath, _vt$21HenchbotGondola_Death);
    InitState(&self->tangleVineTrap, _vt$14TangleVineTrap);
    self->f244 = 0;
    return self;
}
