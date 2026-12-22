/* __Q226NightWatchmanMobileContent9StateData -- 604 bytes.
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

typedef struct NightWatchmanStateData {
    StateMachine machine;                   /* 0x000 */
    State nightWatchmanTakeDown;            /* 0x014 */
    char pad_20[0x18];
    State alertIdleBehavior;                /* 0x038 */
    char pad_44[0xC];
    State alertIdleSearch;                  /* 0x050 */
    char pad_5C[0x10];
    State alertPatrolBehavior;              /* 0x06C */
    char pad_78[0x1C];
    State alertSuspiciousBehavior;          /* 0x094 */
    char pad_A0[0x18];
    State alertDefensiveBehavior;           /* 0x0B8 */
    char pad_C4[0x14];
    State reallyBasicGetHit;                /* 0x0D8 */
    char pad_E4[0x8];
    State nightWatchmanDeath;               /* 0x0EC */
    char pad_F8[0x4];
    State alertMoveToValidFirePos;          /* 0x0FC */
    char pad_108[0x20];
    State alertAttackWait;                  /* 0x128 */
    char pad_134[0x8];
    State alertChase;                       /* 0x13C */
    char pad_148[0x20];
    State alertControllerWait;              /* 0x168 */
    char pad_174[0x14];
    State backAway;                         /* 0x188 */
    char pad_194[0x8];
    State nightWatchmanMelee;               /* 0x19C */
    char pad_1A8[0x10];
    State nightWatchmanFire;                /* 0x1B8 */
    char pad_1C4[0x10];
    State nightWatchmanAlertNotice;         /* 0x1D4 */
    char pad_1E0[0xC];
    State nightWatchmanTangleVineTrapped;   /* 0x1EC */
    char pad_1F8[0x8];
    State hypnotized;                       /* 0x200 */
    char pad_20C[0xC];
    State knucklesKnockback;                /* 0x218 */
} NightWatchmanStateData;

extern const char _vt$5State[];
extern const char _vt$21NightWatchmanTakeDown[];
extern const char _vt$17AlertIdleBehavior[];
extern const char _vt$15AlertIdleSearch[];
extern const char _vt$19AlertPatrolBehavior[];
extern const char _vt$23AlertSuspiciousBehavior[];
extern const char _vt$22AlertDefensiveBehavior[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$18NightWatchmanDeath[];
extern const char _vt$23AlertMoveToValidFirePos[];
extern const char _vt$15AlertAttackWait[];
extern const char _vt$10AlertChase[];
extern const char _vt$19AlertControllerWait[];
extern const char _vt$8BackAway[];
extern const char _vt$18NightWatchmanMelee[];
extern const char _vt$17NightWatchmanFire[];
extern const char _vt$24NightWatchmanAlertNotice[];
extern const char _vt$30NightWatchmanTangleVineTrapped[];
extern const char _vt$10Hypnotized[];
extern const char _vt$17KnucklesKnockback[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

NightWatchmanStateData *__Q226NightWatchmanMobileContent9StateData(NightWatchmanStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->nightWatchmanTakeDown, _vt$21NightWatchmanTakeDown);
    InitState(&self->alertIdleBehavior, _vt$17AlertIdleBehavior);
    InitState(&self->alertIdleSearch, _vt$15AlertIdleSearch);
    InitState(&self->alertPatrolBehavior, _vt$19AlertPatrolBehavior);
    InitState(&self->alertSuspiciousBehavior, _vt$23AlertSuspiciousBehavior);
    InitState(&self->alertDefensiveBehavior, _vt$22AlertDefensiveBehavior);
    InitState(&self->reallyBasicGetHit, _vt$17ReallyBasicGetHit);
    InitState(&self->nightWatchmanDeath, _vt$18NightWatchmanDeath);
    InitState(&self->alertMoveToValidFirePos, _vt$23AlertMoveToValidFirePos);
    InitState(&self->alertAttackWait, _vt$15AlertAttackWait);
    InitState(&self->alertChase, _vt$10AlertChase);
    InitState(&self->alertControllerWait, _vt$19AlertControllerWait);
    InitState(&self->backAway, _vt$8BackAway);
    InitState(&self->nightWatchmanMelee, _vt$18NightWatchmanMelee);
    InitState(&self->nightWatchmanFire, _vt$17NightWatchmanFire);
    InitState(&self->nightWatchmanAlertNotice, _vt$24NightWatchmanAlertNotice);
    InitState(&self->nightWatchmanTangleVineTrapped, _vt$30NightWatchmanTangleVineTrapped);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->knucklesKnockback, _vt$17KnucklesKnockback);
    return self;
}
