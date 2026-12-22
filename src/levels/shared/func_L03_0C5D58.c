/* func_L03_0C5D58 -- 688 bytes.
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
    char pad_14[0x78];
    State arenaPlayAnim;                    /* 0x08C */
    char pad_98[0x8];
    State lizardThugPumpFist;               /* 0x0A0 */
    char pad_AC[0x8];
    State lizardThugTaunt;                  /* 0x0B4 */
    char pad_C0[0xC];
    State lizardThugShivvin;                /* 0x0CC */
    char pad_D8[0x10];
    State arenaRushAttack;                  /* 0x0E8 */
    char pad_F4[0x18];
    State arenaPursue;                      /* 0x10C */
    char pad_118[0xC];
    State lizardThugRetreat;                /* 0x124 */
    char pad_130[0xC];
    State lizardThugFireShot;               /* 0x13C */
    char pad_148[0x14];
    State lizardThugThrowCocktail;          /* 0x15C */
    char pad_168[0x1C];
    State arenaMoveAndFight;                /* 0x184 */
    char pad_190[0x78];
    State lizardThugDeath;                  /* 0x208 */
    char pad_214[0xC];
    State lizardThugPorked;                 /* 0x220 */
    char pad_22C[0x8];
    State arenaGetHit;                      /* 0x234 */
    char pad_240[0xC];
    State arenaGetHit2;                     /* 0x24C */
    char pad_258[0xC];
    State arenaPathFollow;                  /* 0x264 */
    char pad_270[0x18];
    State lizardThugEnterPrison;            /* 0x288 */
    char pad_294[0x20];
    State arenaEnterCafeteria;              /* 0x2B4 */
    char pad_2C0[0x20];
    State arenaEnterYard;                   /* 0x2E0 */
    char pad_2EC[0x20];
    State arenaEnterShower;                 /* 0x30C */
    char pad_318[0x20];
    State arenaStun;                        /* 0x338 */
    char pad_344[0x8];
    State lizardThugThrowHomingBeacon;      /* 0x34C */
    char pad_358[0x14];
    State lizardThugFiresuperShot;          /* 0x36C */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$13ArenaPlayAnim[];
extern const char _vt$19LizardThug_PumpFist[];
extern const char _vt$16LizardThug_Taunt[];
extern const char _vt$18LizardThug_Shivvin[];
extern const char _vt$15ArenaRushAttack[];
extern const char _vt$11ArenaPursue[];
extern const char _vt$18LizardThug_Retreat[];
extern const char _vt$19LizardThug_FireShot[];
extern const char _vt$24LizardThug_ThrowCocktail[];
extern const char _vt$17ArenaMoveAndFight[];
extern const char _vt$16LizardThug_Death[];
extern const char _vt$17LizardThug_Porked[];
extern const char _vt$11ArenaGetHit[];
extern const char _vt$15ArenaPathFollow[];
extern const char _vt$22LizardThug_EnterPrison[];
extern const char _vt$19ArenaEnterCafeteria[];
extern const char _vt$14ArenaEnterYard[];
extern const char _vt$16ArenaEnterShower[];
extern const char _vt$9ArenaStun[];
extern const char _vt$28LizardThug_ThrowHomingBeacon[];
extern const char _vt$24LizardThug_FiresuperShot[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L03_0C5D58(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->arenaPlayAnim, _vt$13ArenaPlayAnim);
    InitState(&self->lizardThugPumpFist, _vt$19LizardThug_PumpFist);
    InitState(&self->lizardThugTaunt, _vt$16LizardThug_Taunt);
    InitState(&self->lizardThugShivvin, _vt$18LizardThug_Shivvin);
    InitState(&self->arenaRushAttack, _vt$15ArenaRushAttack);
    InitState(&self->arenaPursue, _vt$11ArenaPursue);
    InitState(&self->lizardThugRetreat, _vt$18LizardThug_Retreat);
    InitState(&self->lizardThugFireShot, _vt$19LizardThug_FireShot);
    InitState(&self->lizardThugThrowCocktail, _vt$24LizardThug_ThrowCocktail);
    InitState(&self->arenaMoveAndFight, _vt$17ArenaMoveAndFight);
    InitState(&self->lizardThugDeath, _vt$16LizardThug_Death);
    InitState(&self->lizardThugPorked, _vt$17LizardThug_Porked);
    InitState(&self->arenaGetHit, _vt$11ArenaGetHit);
    InitState(&self->arenaGetHit2, _vt$11ArenaGetHit);
    InitState(&self->arenaPathFollow, _vt$15ArenaPathFollow);
    InitState(&self->lizardThugEnterPrison, _vt$22LizardThug_EnterPrison);
    InitState(&self->arenaEnterCafeteria, _vt$19ArenaEnterCafeteria);
    InitState(&self->arenaEnterYard, _vt$14ArenaEnterYard);
    InitState(&self->arenaEnterShower, _vt$16ArenaEnterShower);
    InitState(&self->arenaStun, _vt$9ArenaStun);
    InitState(&self->lizardThugThrowHomingBeacon, _vt$28LizardThug_ThrowHomingBeacon);
    InitState(&self->lizardThugFiresuperShot, _vt$24LizardThug_FiresuperShot);
    return self;
}
