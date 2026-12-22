/* func_L16_0BA6C0 -- 488 bytes.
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
    State playAnimTurn;                     /* 0x014 */
    char pad_20[0x4];
    State amoeboidPath;                     /* 0x024 */
    char pad_30[0x14];
    State amoeboidRoar;                     /* 0x044 */
    char pad_50[0x4];
    State amoeboidBite;                     /* 0x054 */
    char pad_60[0x10];
    State amoeboidSuspended;                /* 0x070 */
    char pad_7C[0x4];
    State amoeboidSpewBaby;                 /* 0x080 */
    char pad_8C[0x18];
    State amoeboidMoveToFirePos;            /* 0x0A4 */
    char pad_B0[0x10];
    State amoeboidPursue;                   /* 0x0C0 */
    char pad_CC[0x18];
    State amoeboidRetreat;                  /* 0x0E4 */
    char pad_F0[0x8];
    State amoeboidSuspicious;               /* 0x0F8 */
    char pad_104[0x8];
    State amoeboidDeath;                    /* 0x10C */
    char pad_118[0xC];
    State basicGetHit;                      /* 0x124 */
    char pad_130[0xC];
    State basicGetHit2;                     /* 0x13C */
    char pad_148[0xC];
    State tangleVineTrap;                   /* 0x154 */
    char pad_160[0x8];
    State hypnotized;                       /* 0x168 */
    char pad_174[0xC];
    State amoeboidKnucklesKnockback;        /* 0x180 */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$12PlayAnimTurn[];
extern const char _vt$13Amoeboid_Path[];
extern const char _vt$13Amoeboid_Roar[];
extern const char _vt$13Amoeboid_Bite[];
extern const char _vt$18Amoeboid_Suspended[];
extern const char _vt$17Amoeboid_SpewBaby[];
extern const char _vt$22Amoeboid_MoveToFirePos[];
extern const char _vt$15Amoeboid_Pursue[];
extern const char _vt$16Amoeboid_Retreat[];
extern const char _vt$19Amoeboid_Suspicious[];
extern const char _vt$14Amoeboid_Death[];
extern const char _vt$11BasicGetHit[];
extern const char _vt$14TangleVineTrap[];
extern const char _vt$10Hypnotized[];
extern const char _vt$26Amoeboid_KnucklesKnockback[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L16_0BA6C0(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->playAnimTurn, _vt$12PlayAnimTurn);
    InitState(&self->amoeboidPath, _vt$13Amoeboid_Path);
    InitState(&self->amoeboidRoar, _vt$13Amoeboid_Roar);
    InitState(&self->amoeboidBite, _vt$13Amoeboid_Bite);
    InitState(&self->amoeboidSuspended, _vt$18Amoeboid_Suspended);
    InitState(&self->amoeboidSpewBaby, _vt$17Amoeboid_SpewBaby);
    InitState(&self->amoeboidMoveToFirePos, _vt$22Amoeboid_MoveToFirePos);
    InitState(&self->amoeboidPursue, _vt$15Amoeboid_Pursue);
    InitState(&self->amoeboidRetreat, _vt$16Amoeboid_Retreat);
    InitState(&self->amoeboidSuspicious, _vt$19Amoeboid_Suspicious);
    InitState(&self->amoeboidDeath, _vt$14Amoeboid_Death);
    InitState(&self->basicGetHit, _vt$11BasicGetHit);
    InitState(&self->basicGetHit2, _vt$11BasicGetHit);
    InitState(&self->tangleVineTrap, _vt$14TangleVineTrap);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->amoeboidKnucklesKnockback, _vt$26Amoeboid_KnucklesKnockback);
    return self;
}
