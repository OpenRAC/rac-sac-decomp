/* func_L19_0D5420 -- 836 bytes.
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

typedef struct EnemyStateData {
    StateMachine machine;                   /* 0x000 */
    State dopplegangerDisguisedIdle;        /* 0x014 */
    char pad_20[0x4];
    State dopplegangerRevealedIdle;         /* 0x024 */
    char pad_30[0x4];
    State dopplegangerGoDisguise;           /* 0x034 */
    char pad_40[0x4];
    State dopplegangerGoReveal;             /* 0x044 */
    char pad_50[0x4];
    State dopplegangerFallApart;            /* 0x054 */
    char pad_60[0xC];
    State dopplegangerPatrol;               /* 0x06C */
    char pad_78[0x8];
    State dopplegangerPatrol2;              /* 0x080 */
    char pad_8C[0x8];
    State dopplegangerSuspicious;           /* 0x094 */
    State dopplegangerReturnHome;           /* 0x0A0 */
    char pad_AC[0x4];
    State dopplegangerReturnHome2;          /* 0x0B0 */
    char pad_BC[0x4];
    State dopplegangerAttack;               /* 0x0C0 */
    char pad_CC[0x4];
    State dopplegangerFireBomb;             /* 0x0D0 */
    char pad_DC[0x14];
    State dopplegangerFireLaser;            /* 0x0F0 */
    char pad_FC[0xC];
    State dopplegangerMelee;                /* 0x108 */
    char pad_114[0xC];
    State dopplegangerChase;                /* 0x120 */
    char pad_12C[0x18];
    State dopplegangerRespawn;              /* 0x144 */
    char pad_150[0x4];
    State dopplegangerRespawn2;             /* 0x154 */
    char pad_160[0x4];
    State dopplegangerGetHitMinor;          /* 0x164 */
    char pad_170[0xC];
    State dopplegangerGetHitMinor2;         /* 0x17C */
    char pad_188[0xC];
    State dopplegangerGetHitMajor;          /* 0x194 */
    char pad_1A0[0x18];
    State dopplegangerDeath;                /* 0x1B8 */
    char pad_1C4[0x4];
    State dopplegangerDisguisedTakeDown;    /* 0x1C8 */
    char pad_1D4[0x18];
    State dopplegangerRevealedTakeDown;     /* 0x1EC */
    char pad_1F8[0x18];
    State dopplegangerKnuckles;             /* 0x210 */
    char pad_21C[0x30];
    State dopplegangerTangleVineTrap;       /* 0x24C */
    char pad_258[0x8];
    State hypnotized;                       /* 0x260 */
    char pad_26C[0xC];
    State dopplegangerCapturedClank;        /* 0x278 */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$26Doppleganger_DisguisedIdle[];
extern const char _vt$25Doppleganger_RevealedIdle[];
extern const char _vt$23Doppleganger_GoDisguise[];
extern const char _vt$21Doppleganger_GoReveal[];
extern const char _vt$22Doppleganger_FallApart[];
extern const char _vt$19Doppleganger_Patrol[];
extern const char _vt$23Doppleganger_Suspicious[];
extern const char _vt$23Doppleganger_ReturnHome[];
extern const char _vt$19Doppleganger_Attack[];
extern const char _vt$21Doppleganger_FireBomb[];
extern const char _vt$22Doppleganger_FireLaser[];
extern const char _vt$18Doppleganger_Melee[];
extern const char _vt$18Doppleganger_Chase[];
extern const char _vt$20Doppleganger_Respawn[];
extern const char _vt$24Doppleganger_GetHitMinor[];
extern const char _vt$24Doppleganger_GetHitMajor[];
extern const char _vt$18Doppleganger_Death[];
extern const char _vt$30Doppleganger_DisguisedTakeDown[];
extern const char _vt$29Doppleganger_RevealedTakeDown[];
extern const char _vt$21Doppleganger_Knuckles[];
extern const char _vt$27Doppleganger_TangleVineTrap[];
extern const char _vt$10Hypnotized[];
extern const char _vt$26Doppleganger_CapturedClank[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L19_0D5420(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->dopplegangerDisguisedIdle, _vt$26Doppleganger_DisguisedIdle);
    InitState(&self->dopplegangerRevealedIdle, _vt$25Doppleganger_RevealedIdle);
    InitState(&self->dopplegangerGoDisguise, _vt$23Doppleganger_GoDisguise);
    InitState(&self->dopplegangerGoReveal, _vt$21Doppleganger_GoReveal);
    InitState(&self->dopplegangerFallApart, _vt$22Doppleganger_FallApart);
    InitState(&self->dopplegangerPatrol, _vt$19Doppleganger_Patrol);
    InitState(&self->dopplegangerPatrol2, _vt$19Doppleganger_Patrol);
    InitState(&self->dopplegangerSuspicious, _vt$23Doppleganger_Suspicious);
    InitState(&self->dopplegangerReturnHome, _vt$23Doppleganger_ReturnHome);
    InitState(&self->dopplegangerReturnHome2, _vt$23Doppleganger_ReturnHome);
    InitState(&self->dopplegangerAttack, _vt$19Doppleganger_Attack);
    InitState(&self->dopplegangerFireBomb, _vt$21Doppleganger_FireBomb);
    InitState(&self->dopplegangerFireLaser, _vt$22Doppleganger_FireLaser);
    InitState(&self->dopplegangerMelee, _vt$18Doppleganger_Melee);
    InitState(&self->dopplegangerChase, _vt$18Doppleganger_Chase);
    InitState(&self->dopplegangerRespawn, _vt$20Doppleganger_Respawn);
    InitState(&self->dopplegangerRespawn2, _vt$20Doppleganger_Respawn);
    InitState(&self->dopplegangerGetHitMinor, _vt$24Doppleganger_GetHitMinor);
    InitState(&self->dopplegangerGetHitMinor2, _vt$24Doppleganger_GetHitMinor);
    InitState(&self->dopplegangerGetHitMajor, _vt$24Doppleganger_GetHitMajor);
    InitState(&self->dopplegangerDeath, _vt$18Doppleganger_Death);
    InitState(&self->dopplegangerDisguisedTakeDown, _vt$30Doppleganger_DisguisedTakeDown);
    InitState(&self->dopplegangerRevealedTakeDown, _vt$29Doppleganger_RevealedTakeDown);
    InitState(&self->dopplegangerKnuckles, _vt$21Doppleganger_Knuckles);
    InitState(&self->dopplegangerTangleVineTrap, _vt$27Doppleganger_TangleVineTrap);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->dopplegangerCapturedClank, _vt$26Doppleganger_CapturedClank);
    return self;
}
