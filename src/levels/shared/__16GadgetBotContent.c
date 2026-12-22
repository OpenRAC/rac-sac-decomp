/* __16GadgetBotContent -- 972 bytes.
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

typedef struct GadgetBotContent {
    char pad_00[0x20];
    int f20;                                /* 0x020 */
    StateMachine machine;                   /* 0x024 */
    StateMachine machine2;                  /* 0x038 */
    State gadgetBotWait;                    /* 0x04C */
    State gadgetBotAttack;                  /* 0x058 */
    char pad_64[0x8];
    State gadgetBotFall;                    /* 0x06C */
    State gadgetBotInStack;                 /* 0x078 */
    State gadgetBotOnStack;                 /* 0x084 */
    State gadgetBotFollow;                  /* 0x090 */
    State gadgetBotAggressive;              /* 0x09C */
    State gadgetBotRepair;                  /* 0x0A8 */
    State gadgetBotGetHit;                  /* 0x0B4 */
    char pad_C0[0x4];
    State gadgetBotDeath;                   /* 0x0C4 */
    State gadgetBotHoldLever;               /* 0x0D0 */
    State gadgetBotSwing;                   /* 0x0DC */
    State gadgetBotShocked;                 /* 0x0E8 */
    State gadgetBotCelebrate;               /* 0x0F4 */
    char pad_100[0x4];
    State gadgetBotInWheel;                 /* 0x104 */
    State gadgetBotExitWheel;               /* 0x110 */
    State gBPOnGround;                      /* 0x11C */
    State gadgetBotAttack2;                 /* 0x128 */
    char pad_134[0x8];
    State gadgetBotFall2;                   /* 0x13C */
    State gadgetBotGetOnStack;              /* 0x148 */
    State gadgetBotControlStack;            /* 0x154 */
    State gadgetBotGetHit2;                 /* 0x160 */
    char pad_16C[0x4];
    State gadgetBotDeath2;                  /* 0x170 */
    State gadgetBotCelebrate2;              /* 0x17C */
    char pad_188[0x4];
    State gBPRepair;                        /* 0x18C */
    State gBPWheel;                         /* 0x198 */
    State gBPBiteLever;                     /* 0x1A4 */
    State gadgetBotSwing2;                  /* 0x1B0 */
    State gadgetBotShocked2;                /* 0x1BC */
    State gadgetBotGetHelm;                 /* 0x1C8 */
    State gBPGoToScanner;                   /* 0x1D4 */
} GadgetBotContent;

extern const char _vt$5State[];
extern const char _vt$13GadgetBotWait[];
extern const char _vt$15GadgetBotAttack[];
extern const char _vt$13GadgetBotFall[];
extern const char _vt$16GadgetBotInStack[];
extern const char _vt$16GadgetBotOnStack[];
extern const char _vt$15GadgetBotFollow[];
extern const char _vt$19GadgetBotAggressive[];
extern const char _vt$15GadgetBotRepair[];
extern const char _vt$15GadgetBotGetHit[];
extern const char _vt$14GadgetBotDeath[];
extern const char _vt$18GadgetBotHoldLever[];
extern const char _vt$14GadgetBotSwing[];
extern const char _vt$16GadgetBotShocked[];
extern const char _vt$18GadgetBotCelebrate[];
extern const char _vt$16GadgetBotInWheel[];
extern const char _vt$18GadgetBotExitWheel[];
extern const char _vt$12GBP_OnGround[];
extern const char _vt$19GadgetBotGetOnStack[];
extern const char _vt$21GadgetBotControlStack[];
extern const char _vt$10GBP_Repair[];
extern const char _vt$9GBP_Wheel[];
extern const char _vt$13GBP_BiteLever[];
extern const char _vt$16GadgetBotGetHelm[];
extern const char _vt$15GBP_GoToScanner[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

GadgetBotContent *__16GadgetBotContent(GadgetBotContent *self)
{
    self->f20 = 0;
    __12StateMachine(&self->machine);
    __12StateMachine(&self->machine2);
    InitState(&self->gadgetBotWait, _vt$13GadgetBotWait);
    InitState(&self->gadgetBotAttack, _vt$15GadgetBotAttack);
    InitState(&self->gadgetBotFall, _vt$13GadgetBotFall);
    InitState(&self->gadgetBotInStack, _vt$16GadgetBotInStack);
    InitState(&self->gadgetBotOnStack, _vt$16GadgetBotOnStack);
    InitState(&self->gadgetBotFollow, _vt$15GadgetBotFollow);
    InitState(&self->gadgetBotAggressive, _vt$19GadgetBotAggressive);
    InitState(&self->gadgetBotRepair, _vt$15GadgetBotRepair);
    InitState(&self->gadgetBotGetHit, _vt$15GadgetBotGetHit);
    InitState(&self->gadgetBotDeath, _vt$14GadgetBotDeath);
    InitState(&self->gadgetBotHoldLever, _vt$18GadgetBotHoldLever);
    InitState(&self->gadgetBotSwing, _vt$14GadgetBotSwing);
    InitState(&self->gadgetBotShocked, _vt$16GadgetBotShocked);
    InitState(&self->gadgetBotCelebrate, _vt$18GadgetBotCelebrate);
    InitState(&self->gadgetBotInWheel, _vt$16GadgetBotInWheel);
    InitState(&self->gadgetBotExitWheel, _vt$18GadgetBotExitWheel);
    InitState(&self->gBPOnGround, _vt$12GBP_OnGround);
    InitState(&self->gadgetBotAttack2, _vt$15GadgetBotAttack);
    InitState(&self->gadgetBotFall2, _vt$13GadgetBotFall);
    InitState(&self->gadgetBotGetOnStack, _vt$19GadgetBotGetOnStack);
    InitState(&self->gadgetBotControlStack, _vt$21GadgetBotControlStack);
    InitState(&self->gadgetBotGetHit2, _vt$15GadgetBotGetHit);
    InitState(&self->gadgetBotDeath2, _vt$14GadgetBotDeath);
    InitState(&self->gadgetBotCelebrate2, _vt$18GadgetBotCelebrate);
    InitState(&self->gBPRepair, _vt$10GBP_Repair);
    InitState(&self->gBPWheel, _vt$9GBP_Wheel);
    InitState(&self->gBPBiteLever, _vt$13GBP_BiteLever);
    InitState(&self->gadgetBotSwing2, _vt$14GadgetBotSwing);
    InitState(&self->gadgetBotShocked2, _vt$16GadgetBotShocked);
    InitState(&self->gadgetBotGetHelm, _vt$16GadgetBotGetHelm);
    InitState(&self->gBPGoToScanner, _vt$15GBP_GoToScanner);
    return self;
}
