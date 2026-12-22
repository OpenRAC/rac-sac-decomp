/* __23HenchbotCarnivalContent -- 452 bytes.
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

typedef struct HenchbotCarnivalContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x50];
    StateMachine machine;                   /* 0x058 */
    State henchbotCarnivalIdle;             /* 0x06C */
    State henchbotCarnivalWait;             /* 0x078 */
    State henchbotCarnivalGoToTarget;       /* 0x084 */
    char pad_90[0x20];
    State henchbotCarnivalTurn;             /* 0x0B0 */
    char pad_BC[0x14];
    State henchbotCarnivalChargeAttack;     /* 0x0D0 */
    State henchbotCarnivalBite;             /* 0x0DC */
    char pad_E8[0xC];
    State henchbotCarnivalJumpDown;         /* 0x0F4 */
    State basicGetHit;                      /* 0x100 */
    char pad_10C[0xC];
    State basicGetHit2;                     /* 0x118 */
    char pad_124[0xC];
    State henchbotCarnivalKnucklesKnockback;/* 0x130 */
    char pad_13C[0x30];
    State henchbotStuck;                    /* 0x16C */
    char pad_178[0x10];
    State henchbotCarnivalDeath;            /* 0x188 */
    State tangleVineTrap;                   /* 0x194 */
    char pad_1A0[0x8];
    State hypnotized;                       /* 0x1A8 */
    char pad_1B4[0xC];
    int f1C0;                               /* 0x1C0 */
} HenchbotCarnivalContent;

extern const char _vt$5State[];
extern const char _vt$23HenchbotCarnivalContent[];
extern const char _vt$21HenchbotCarnival_Idle[];
extern const char _vt$21HenchbotCarnival_Wait[];
extern const char _vt$27HenchbotCarnival_GoToTarget[];
extern const char _vt$21HenchbotCarnival_Turn[];
extern const char _vt$29HenchbotCarnival_ChargeAttack[];
extern const char _vt$21HenchbotCarnival_Bite[];
extern const char _vt$25HenchbotCarnival_JumpDown[];
extern const char _vt$11BasicGetHit[];
extern const char _vt$34HenchbotCarnival_KnucklesKnockback[];
extern const char _vt$13HenchbotStuck[];
extern const char _vt$22HenchbotCarnival_Death[];
extern const char _vt$14TangleVineTrap[];
extern const char _vt$10Hypnotized[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

HenchbotCarnivalContent *__23HenchbotCarnivalContent(HenchbotCarnivalContent *self)
{
    self->vtbl = _vt$23HenchbotCarnivalContent;
    __12StateMachine(&self->machine);
    InitState(&self->henchbotCarnivalIdle, _vt$21HenchbotCarnival_Idle);
    InitState(&self->henchbotCarnivalWait, _vt$21HenchbotCarnival_Wait);
    InitState(&self->henchbotCarnivalGoToTarget, _vt$27HenchbotCarnival_GoToTarget);
    InitState(&self->henchbotCarnivalTurn, _vt$21HenchbotCarnival_Turn);
    InitState(&self->henchbotCarnivalChargeAttack, _vt$29HenchbotCarnival_ChargeAttack);
    InitState(&self->henchbotCarnivalBite, _vt$21HenchbotCarnival_Bite);
    InitState(&self->henchbotCarnivalJumpDown, _vt$25HenchbotCarnival_JumpDown);
    InitState(&self->basicGetHit, _vt$11BasicGetHit);
    InitState(&self->basicGetHit2, _vt$11BasicGetHit);
    InitState(&self->henchbotCarnivalKnucklesKnockback, _vt$34HenchbotCarnival_KnucklesKnockback);
    InitState(&self->henchbotStuck, _vt$13HenchbotStuck);
    InitState(&self->henchbotCarnivalDeath, _vt$22HenchbotCarnival_Death);
    InitState(&self->tangleVineTrap, _vt$14TangleVineTrap);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    self->f1C0 = 0;
    return self;
}
