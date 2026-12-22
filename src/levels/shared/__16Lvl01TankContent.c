/* __16Lvl01TankContent -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of an enemy: its state machine and the object of
 * every state it can be in.
 */

typedef unsigned int u32;

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

/* The attack of the tank keeps the target it chose, none at first. */
typedef struct TankAttack {
    State state;                            /* 0x00 */
    char pad_0C[8];
    u32 target;                             /* 0x14 */
} TankAttack;

typedef struct Lvl01TankContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x18];
    StateMachine machine;                   /* 0x020 */
    char pad_34[0x30];
    State alertIdleBehavior;                /* 0x064 */
    char pad_70[0xC];
    State alertPatrolBehavior;              /* 0x07C */
    char pad_88[0x1C];
    State alertSuspiciousBehavior;          /* 0x0A4 */
    char pad_B0[0x18];
    State alertDefensiveBehavior;           /* 0x0C8 */
    char pad_D4[0x14];
    State alertMoveToValidFirePosLOS;       /* 0x0E8 */
    char pad_F4[0x18];
    State alertChase;                       /* 0x10C */
    char pad_118[0x20];
    State alertAttackWait;                  /* 0x138 */
    char pad_144[0x8];
    TankAttack lvl01TankAttackNew;          /* 0x14C */
    State lvl01TankSnipe;                   /* 0x164 */
    char pad_170[0x10];
    State lvl01TankGetHit;                  /* 0x180 */
    char pad_18C[0x8];
    State lvl01TankDeath;                   /* 0x194 */
    char pad_1A0[0x1C];
    State alertNotice;                      /* 0x1BC */
    char pad_1C8[0xC];
    State lvl01TankMelee;                   /* 0x1D4 */
    char pad_1E0[0x10];
    State balconyTrap;                      /* 0x1F0 */
    char pad_1FC[0xC];
    State balconyRespawnPath;               /* 0x208 */
    char pad_214[0x20];
    State lvl01TankTakeDown;                /* 0x234 */
    char pad_240[0x18];
    State alertControllerWait;              /* 0x258 */
    char pad_264[0x14];
    State lvl01TankLOSCheck;                /* 0x278 */
    char pad_284[0x8];
    State hypnotized;                       /* 0x28C */
    char pad_298[0xC];
    State lvl01TankKnucklesKnockback;       /* 0x2A4 */
    char pad_2B0[0x34];
    int f2E4;                               /* 0x2E4 */
} Lvl01TankContent;

extern const char _vt$5State[];
extern const char _vt$16Lvl01TankContent[];
extern const char _vt$17AlertIdleBehavior[];
extern const char _vt$19AlertPatrolBehavior[];
extern const char _vt$23AlertSuspiciousBehavior[];
extern const char _vt$22AlertDefensiveBehavior[];
extern const char _vt$26AlertMoveToValidFirePosLOS[];
extern const char _vt$10AlertChase[];
extern const char _vt$15AlertAttackWait[];
extern const char _vt$18Lvl01TankAttackNew[];
extern const char _vt$14Lvl01TankSnipe[];
extern const char _vt$15Lvl01TankGetHit[];
extern const char _vt$14Lvl01TankDeath[];
extern const char _vt$11AlertNotice[];
extern const char _vt$14Lvl01TankMelee[];
extern const char _vt$11BalconyTrap[];
extern const char _vt$18BalconyRespawnPath[];
extern const char _vt$17Lvl01TankTakeDown[];
extern const char _vt$19AlertControllerWait[];
extern const char _vt$17Lvl01TankLOSCheck[];
extern const char _vt$10Hypnotized[];
extern const char _vt$26Lvl01TankKnucklesKnockback[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

static __inline__ void InitTankAttack(TankAttack *self)
{
    self->state.vtbl = _vt$5State;
    self->state.f0 = 0;
    self->state.f4 = 0;
    self->state.vtbl = _vt$18Lvl01TankAttackNew;
    self->target = 0x80000000;
}

Lvl01TankContent *__16Lvl01TankContent(Lvl01TankContent *self)
{
    self->vtbl = _vt$16Lvl01TankContent;
    __12StateMachine(&self->machine);
    InitState(&self->alertIdleBehavior, _vt$17AlertIdleBehavior);
    InitState(&self->alertPatrolBehavior, _vt$19AlertPatrolBehavior);
    InitState(&self->alertSuspiciousBehavior, _vt$23AlertSuspiciousBehavior);
    InitState(&self->alertDefensiveBehavior, _vt$22AlertDefensiveBehavior);
    InitState(&self->alertMoveToValidFirePosLOS, _vt$26AlertMoveToValidFirePosLOS);
    InitState(&self->alertChase, _vt$10AlertChase);
    InitState(&self->alertAttackWait, _vt$15AlertAttackWait);
    InitTankAttack(&self->lvl01TankAttackNew);
    InitState(&self->lvl01TankSnipe, _vt$14Lvl01TankSnipe);
    InitState(&self->lvl01TankGetHit, _vt$15Lvl01TankGetHit);
    InitState(&self->lvl01TankDeath, _vt$14Lvl01TankDeath);
    InitState(&self->alertNotice, _vt$11AlertNotice);
    InitState(&self->lvl01TankMelee, _vt$14Lvl01TankMelee);
    InitState(&self->balconyTrap, _vt$11BalconyTrap);
    InitState(&self->balconyRespawnPath, _vt$18BalconyRespawnPath);
    InitState(&self->lvl01TankTakeDown, _vt$17Lvl01TankTakeDown);
    InitState(&self->alertControllerWait, _vt$19AlertControllerWait);
    InitState(&self->lvl01TankLOSCheck, _vt$17Lvl01TankLOSCheck);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->lvl01TankKnucklesKnockback, _vt$26Lvl01TankKnucklesKnockback);
    self->f2E4 = 0;
    return self;
}
