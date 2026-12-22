/* __12ExpatContent -- 544 bytes.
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

typedef struct ExpatContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x4C];
    StateMachine machine;                   /* 0x054 */
    char pad_68[0x28];
    Quat rotation;                          /* 0x090 */
    char pad_A0[0x10];
    Quat rotation2;                         /* 0x0B0 */
    char pad_C0[0x8];
    State expatIdle;                        /* 0x0C8 */
    char pad_D4[0xC];
    State alertSuspiciousBehavior;          /* 0x0E0 */
    char pad_EC[0x18];
    State alertChase;                       /* 0x104 */
    char pad_110[0x20];
    State expatStateEngaging;               /* 0x130 */
    char pad_13C[0x20];
    State expatStateBackAway;               /* 0x15C */
    char pad_168[0x8];
    State alertMelee;                       /* 0x170 */
    char pad_17C[0x10];
    State expatSnipe;                       /* 0x18C */
    char pad_198[0x10];
    State expatTurnToTarget;                /* 0x1A8 */
    char pad_1B4[0x8];
    State reallyBasicGetHit;                /* 0x1BC */
    char pad_1C8[0x8];
    State expatDeath;                       /* 0x1D0 */
    char pad_1DC[0x1C];
    State enemyTakeDown;                    /* 0x1F8 */
    char pad_204[0x18];
    State balconyTrap;                      /* 0x21C */
    char pad_228[0xC];
    State balconyRespawnPath;               /* 0x234 */
    char pad_240[0x20];
    State hypnotized;                       /* 0x260 */
    char pad_26C[0xC];
    State expatStateKnucklesKnockback;      /* 0x278 */
    char pad_284[0x30];
    int f2B4;                               /* 0x2B4 */
} ExpatContent;

extern const char _vt$5State[];
extern const char _vt$12ExpatContent[];
extern const char _vt$10Expat_Idle[];
extern const char _vt$23AlertSuspiciousBehavior[];
extern const char _vt$10AlertChase[];
extern const char _vt$19ExpatState_Engaging[];
extern const char _vt$19ExpatState_BackAway[];
extern const char _vt$10AlertMelee[];
extern const char _vt$11Expat_Snipe[];
extern const char _vt$18Expat_TurnToTarget[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$11Expat_Death[];
extern const char _vt$13EnemyTakeDown[];
extern const char _vt$11BalconyTrap[];
extern const char _vt$18BalconyRespawnPath[];
extern const char _vt$10Hypnotized[];
extern const char _vt$28ExpatState_KnucklesKnockback[];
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

ExpatContent *__12ExpatContent(ExpatContent *self)
{
    self->vtbl = _vt$12ExpatContent;
    __12StateMachine(&self->machine);
    InitQuat(&self->rotation);
    InitQuat(&self->rotation2);
    InitState(&self->expatIdle, _vt$10Expat_Idle);
    InitState(&self->alertSuspiciousBehavior, _vt$23AlertSuspiciousBehavior);
    InitState(&self->alertChase, _vt$10AlertChase);
    InitState(&self->expatStateEngaging, _vt$19ExpatState_Engaging);
    InitState(&self->expatStateBackAway, _vt$19ExpatState_BackAway);
    InitState(&self->alertMelee, _vt$10AlertMelee);
    InitState(&self->expatSnipe, _vt$11Expat_Snipe);
    InitState(&self->expatTurnToTarget, _vt$18Expat_TurnToTarget);
    InitState(&self->reallyBasicGetHit, _vt$17ReallyBasicGetHit);
    InitState(&self->expatDeath, _vt$11Expat_Death);
    InitState(&self->enemyTakeDown, _vt$13EnemyTakeDown);
    InitState(&self->balconyTrap, _vt$11BalconyTrap);
    InitState(&self->balconyRespawnPath, _vt$18BalconyRespawnPath);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->expatStateKnucklesKnockback, _vt$28ExpatState_KnucklesKnockback);
    self->f2B4 = 0;
    return self;
}
