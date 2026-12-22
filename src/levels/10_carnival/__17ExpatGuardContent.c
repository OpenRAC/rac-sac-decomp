/* __17ExpatGuardContent -- 580 bytes.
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

typedef struct ExpatGuardContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x20];
    StateMachine machine;                   /* 0x028 */
    char pad_3C[0x7C];
    Quat rotation;                          /* 0x0B8 */
    char pad_C8[0x10];
    Quat rotation2;                         /* 0x0D8 */
    char pad_E8[0x8];
    State expatGuardStateFollowKingpin;     /* 0x0F0 */
    State expatGuardStateCatchKingpin;      /* 0x0FC */
    State expatGuardStateLeftBehind;        /* 0x108 */
    State expatGuardStateSuspicious;        /* 0x114 */
    State expatGuardStateEngaging;          /* 0x120 */
    char pad_12C[0x1C];
    State basicGetHitWithGetDesiredState;   /* 0x148 */
    char pad_154[0xC];
    State basicGetHitWithGetDesiredState2;  /* 0x160 */
    char pad_16C[0xC];
    State expatGuardStateKnucklesKnockback; /* 0x178 */
    char pad_184[0x30];
    State expatGuardStateDeath;             /* 0x1B4 */
    State expatGuardStateCapturedClank;     /* 0x1C0 */
    State expatGuardStateEnemyTakeDown;     /* 0x1CC */
    char pad_1D8[0x18];
    State expatGuardStateMelee;             /* 0x1F0 */
    char pad_1FC[0xC];
    State expatGuardStateBackAway;          /* 0x208 */
    char pad_214[0x8];
    State expatGuardStateChase;             /* 0x21C */
    char pad_228[0x18];
    State tangleVineTrap;                   /* 0x240 */
    char pad_24C[0x8];
    State hypnotized;                       /* 0x254 */
    char pad_260[0xC];
    int f26C;                               /* 0x26C */
} ExpatGuardContent;

extern const char _vt$5State[];
extern const char _vt$17ExpatGuardContent[];
extern const char _vt$29ExpatGuardState_FollowKingpin[];
extern const char _vt$28ExpatGuardState_CatchKingpin[];
extern const char _vt$26ExpatGuardState_LeftBehind[];
extern const char _vt$26ExpatGuardState_Suspicious[];
extern const char _vt$24ExpatGuardState_Engaging[];
extern const char _vt$30BasicGetHitWithGetDesiredState[];
extern const char _vt$33ExpatGuardState_KnucklesKnockback[];
extern const char _vt$21ExpatGuardState_Death[];
extern const char _vt$29ExpatGuardState_CapturedClank[];
extern const char _vt$29ExpatGuardState_EnemyTakeDown[];
extern const char _vt$21ExpatGuardState_Melee[];
extern const char _vt$24ExpatGuardState_BackAway[];
extern const char _vt$21ExpatGuardState_Chase[];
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

static __inline__ void InitQuat(Quat *self)
{
    self->x = 0.0f;
    self->y = 0.0f;
    self->z = 0.0f;
    self->w = 1.0f;
}

ExpatGuardContent *__17ExpatGuardContent(ExpatGuardContent *self)
{
    self->vtbl = _vt$17ExpatGuardContent;
    __12StateMachine(&self->machine);
    InitQuat(&self->rotation);
    InitQuat(&self->rotation2);
    InitState(&self->expatGuardStateFollowKingpin, _vt$29ExpatGuardState_FollowKingpin);
    InitState(&self->expatGuardStateCatchKingpin, _vt$28ExpatGuardState_CatchKingpin);
    InitState(&self->expatGuardStateLeftBehind, _vt$26ExpatGuardState_LeftBehind);
    InitState(&self->expatGuardStateSuspicious, _vt$26ExpatGuardState_Suspicious);
    InitState(&self->expatGuardStateEngaging, _vt$24ExpatGuardState_Engaging);
    InitState(&self->basicGetHitWithGetDesiredState, _vt$30BasicGetHitWithGetDesiredState);
    InitState(&self->basicGetHitWithGetDesiredState2, _vt$30BasicGetHitWithGetDesiredState);
    InitState(&self->expatGuardStateKnucklesKnockback, _vt$33ExpatGuardState_KnucklesKnockback);
    InitState(&self->expatGuardStateDeath, _vt$21ExpatGuardState_Death);
    InitState(&self->expatGuardStateCapturedClank, _vt$29ExpatGuardState_CapturedClank);
    InitState(&self->expatGuardStateEnemyTakeDown, _vt$29ExpatGuardState_EnemyTakeDown);
    InitState(&self->expatGuardStateMelee, _vt$21ExpatGuardState_Melee);
    InitState(&self->expatGuardStateBackAway, _vt$24ExpatGuardState_BackAway);
    InitState(&self->expatGuardStateChase, _vt$21ExpatGuardState_Chase);
    InitState(&self->tangleVineTrap, _vt$14TangleVineTrap);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    self->f26C = 0;
    return self;
}
