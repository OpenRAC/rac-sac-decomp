/* func_L16_0BED10 -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of a small amoeboid: its state machine and the object
 * of every state it can be in.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/func_L16_0BA6C0.c.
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
    State path;                             /* 0x024 */
    char pad_30[0x14];
    State moveToAttackPos;                  /* 0x044 */
    char pad_50[0x10];
    State kamikaze;                         /* 0x060 */
    char pad_6C[0x18];
    State suspended;                        /* 0x084 */
    char pad_90[0x4];
    State melee;                            /* 0x094 */
    char pad_A0[0x10];
    State spewed;                           /* 0x0B0 */
    State budded;                           /* 0x0BC */
    State suspicious;                       /* 0x0C8 */
    char pad_D4[0x8];
    State death;                            /* 0x0DC */
    char pad_E8[0xC];
    State basicGetHit;                      /* 0x0F4 */
    char pad_100[0xC];
    State basicGetHit2;                     /* 0x10C */
    char pad_118[0xC];
    State tangleVineTrap;                   /* 0x124 */
    char pad_130[0x8];
    State hypnotized;                       /* 0x138 */
    char pad_144[0xC];
    State knucklesKnockback;                /* 0x150 */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$12PlayAnimTurn[];
extern const char _vt$18AmoeboidSmall_Path[];
extern const char _vt$29AmoeboidSmall_MoveToAttackPos[];
extern const char _vt$22AmoeboidSmall_Kamikaze[];
extern const char _vt$23AmoeboidSmall_Suspended[];
extern const char _vt$19AmoeboidSmall_Melee[];
extern const char _vt$20AmoeboidSmall_Spewed[];
extern const char _vt$20AmoeboidSmall_Budded[];
extern const char _vt$24AmoeboidSmall_Suspicious[];
extern const char _vt$19AmoeboidSmall_Death[];
extern const char _vt$11BasicGetHit[];
extern const char _vt$14TangleVineTrap[];
extern const char _vt$10Hypnotized[];
extern const char _vt$31AmoeboidSmall_KnucklesKnockback[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L16_0BED10(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->playAnimTurn, _vt$12PlayAnimTurn);
    InitState(&self->path, _vt$18AmoeboidSmall_Path);
    InitState(&self->moveToAttackPos, _vt$29AmoeboidSmall_MoveToAttackPos);
    InitState(&self->kamikaze, _vt$22AmoeboidSmall_Kamikaze);
    InitState(&self->suspended, _vt$23AmoeboidSmall_Suspended);
    InitState(&self->melee, _vt$19AmoeboidSmall_Melee);
    InitState(&self->spewed, _vt$20AmoeboidSmall_Spewed);
    InitState(&self->budded, _vt$20AmoeboidSmall_Budded);
    InitState(&self->suspicious, _vt$24AmoeboidSmall_Suspicious);
    InitState(&self->death, _vt$19AmoeboidSmall_Death);
    InitState(&self->basicGetHit, _vt$11BasicGetHit);
    InitState(&self->basicGetHit2, _vt$11BasicGetHit);
    InitState(&self->tangleVineTrap, _vt$14TangleVineTrap);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->knucklesKnockback, _vt$31AmoeboidSmall_KnucklesKnockback);
    return self;
}
