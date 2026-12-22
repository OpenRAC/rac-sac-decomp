/* func_L16_0C7848 -- 824 bytes.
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
    State boltThiefIdle;                    /* 0x014 */
    char pad_20[0x4];
    State boltThiefSuckFace;                /* 0x024 */
    char pad_30[0xC];
    State boltThiefLookAround;              /* 0x03C */
    char pad_48[0xC];
    State boltThiefLaugh;                   /* 0x054 */
    char pad_60[0x4];
    State boltThiefGetMadLoot;              /* 0x064 */
    State boltThiefPatrol;                  /* 0x070 */
    char pad_7C[0x4];
    State boltThiefAlert;                   /* 0x080 */
    char pad_8C[0x4];
    State boltThiefSuspicious;              /* 0x090 */
    char pad_9C[0x18];
    State boltThiefDefensive;               /* 0x0B4 */
    char pad_C0[0x14];
    State boltThiefBoltBomb;                /* 0x0D4 */
    char pad_E0[0x14];
    State boltThiefHoover;                  /* 0x0F4 */
    State boltThiefReturnHome;              /* 0x100 */
    State boltThiefMoveToValidFirePos;      /* 0x10C */
    char pad_118[0x14];
    State boltThiefAttack;                  /* 0x12C */
    char pad_138[0x4];
    State boltThiefFallIntoCombat;          /* 0x13C */
    State boltThiefTakeDown;                /* 0x148 */
    char pad_154[0x18];
    State reallyBasicGetHit;                /* 0x16C */
    char pad_178[0x8];
    State reallyBasicGetHit2;               /* 0x180 */
    char pad_18C[0x8];
    State basicKnockback;                   /* 0x194 */
    char pad_1A0[0x3C];
    State boltThiefKnucklesKnockback;       /* 0x1DC */
    char pad_1E8[0x30];
    State boltThiefDeath;                   /* 0x218 */
    char pad_224[0x4];
    State boltThiefRespawn;                 /* 0x228 */
    State boltThiefTangleVineTrap;          /* 0x234 */
    char pad_240[0x8];
    State hypnotized;                       /* 0x248 */
    char pad_254[0xC];
    State boltThiefJumpDown;                /* 0x260 */
    State boltThiefCapturedClank;           /* 0x26C */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$14BoltThief_Idle[];
extern const char _vt$18BoltThief_SuckFace[];
extern const char _vt$20BoltThief_LookAround[];
extern const char _vt$15BoltThief_Laugh[];
extern const char _vt$20BoltThief_GetMadLoot[];
extern const char _vt$16BoltThief_Patrol[];
extern const char _vt$15BoltThief_Alert[];
extern const char _vt$20BoltThief_Suspicious[];
extern const char _vt$19BoltThief_Defensive[];
extern const char _vt$18BoltThief_BoltBomb[];
extern const char _vt$16BoltThief_Hoover[];
extern const char _vt$20BoltThief_ReturnHome[];
extern const char _vt$28BoltThief_MoveToValidFirePos[];
extern const char _vt$16BoltThief_Attack[];
extern const char _vt$24BoltThief_FallIntoCombat[];
extern const char _vt$18BoltThief_TakeDown[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$14BasicKnockback[];
extern const char _vt$27BoltThief_KnucklesKnockback[];
extern const char _vt$15BoltThief_Death[];
extern const char _vt$17BoltThief_Respawn[];
extern const char _vt$24BoltThief_TangleVineTrap[];
extern const char _vt$10Hypnotized[];
extern const char _vt$18BoltThief_JumpDown[];
extern const char _vt$23BoltThief_CapturedClank[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L16_0C7848(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->boltThiefIdle, _vt$14BoltThief_Idle);
    InitState(&self->boltThiefSuckFace, _vt$18BoltThief_SuckFace);
    InitState(&self->boltThiefLookAround, _vt$20BoltThief_LookAround);
    InitState(&self->boltThiefLaugh, _vt$15BoltThief_Laugh);
    InitState(&self->boltThiefGetMadLoot, _vt$20BoltThief_GetMadLoot);
    InitState(&self->boltThiefPatrol, _vt$16BoltThief_Patrol);
    InitState(&self->boltThiefAlert, _vt$15BoltThief_Alert);
    InitState(&self->boltThiefSuspicious, _vt$20BoltThief_Suspicious);
    InitState(&self->boltThiefDefensive, _vt$19BoltThief_Defensive);
    InitState(&self->boltThiefBoltBomb, _vt$18BoltThief_BoltBomb);
    InitState(&self->boltThiefHoover, _vt$16BoltThief_Hoover);
    InitState(&self->boltThiefReturnHome, _vt$20BoltThief_ReturnHome);
    InitState(&self->boltThiefMoveToValidFirePos, _vt$28BoltThief_MoveToValidFirePos);
    InitState(&self->boltThiefAttack, _vt$16BoltThief_Attack);
    InitState(&self->boltThiefFallIntoCombat, _vt$24BoltThief_FallIntoCombat);
    InitState(&self->boltThiefTakeDown, _vt$18BoltThief_TakeDown);
    InitState(&self->reallyBasicGetHit, _vt$17ReallyBasicGetHit);
    InitState(&self->reallyBasicGetHit2, _vt$17ReallyBasicGetHit);
    InitState(&self->basicKnockback, _vt$14BasicKnockback);
    InitState(&self->boltThiefKnucklesKnockback, _vt$27BoltThief_KnucklesKnockback);
    InitState(&self->boltThiefDeath, _vt$15BoltThief_Death);
    InitState(&self->boltThiefRespawn, _vt$17BoltThief_Respawn);
    InitState(&self->boltThiefTangleVineTrap, _vt$24BoltThief_TangleVineTrap);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->boltThiefJumpDown, _vt$18BoltThief_JumpDown);
    InitState(&self->boltThiefCapturedClank, _vt$23BoltThief_CapturedClank);
    return self;
}
