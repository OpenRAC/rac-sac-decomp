/* func_L03_0D9F60 -- 524 bytes.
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
    State tyranoidJeer;                     /* 0x0A0 */
    char pad_AC[0x10];
    State tyranoidFlinch;                   /* 0x0BC */
    char pad_C8[0xC];
    State arenaSwarm;                       /* 0x0D4 */
    char pad_E0[0x18];
    State arenaMelee;                       /* 0x0F8 */
    char pad_104[0x10];
    State tyranoidRollAttack;               /* 0x114 */
    char pad_120[0x18];
    State tyranoidSuperRollAttack;          /* 0x138 */
    char pad_144[0x18];
    State tyranoidDeath;                    /* 0x15C */
    char pad_168[0xC];
    State arenaGetHit;                      /* 0x174 */
    char pad_180[0xC];
    State tyranoidPorked;                   /* 0x18C */
    char pad_198[0x8];
    State arenaPathFollow;                  /* 0x1A0 */
    char pad_1AC[0x18];
    State arenaEnterPrison;                 /* 0x1C4 */
    char pad_1D0[0x20];
    State arenaEnterCafeteria;              /* 0x1F0 */
    char pad_1FC[0x20];
    State arenaEnterYard;                   /* 0x21C */
    char pad_228[0x20];
    State arenaEnterShower;                 /* 0x248 */
    char pad_254[0x20];
    State tyranoidLaunchFromTube;           /* 0x274 */
    char pad_280[0x4];
    State arenaStun;                        /* 0x284 */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$13ArenaPlayAnim[];
extern const char _vt$13Tyranoid_Jeer[];
extern const char _vt$15Tyranoid_Flinch[];
extern const char _vt$10ArenaSwarm[];
extern const char _vt$10ArenaMelee[];
extern const char _vt$19Tyranoid_RollAttack[];
extern const char _vt$24Tyranoid_SuperRollAttack[];
extern const char _vt$14Tyranoid_Death[];
extern const char _vt$11ArenaGetHit[];
extern const char _vt$15Tyranoid_Porked[];
extern const char _vt$15ArenaPathFollow[];
extern const char _vt$16ArenaEnterPrison[];
extern const char _vt$19ArenaEnterCafeteria[];
extern const char _vt$14ArenaEnterYard[];
extern const char _vt$16ArenaEnterShower[];
extern const char _vt$23Tyranoid_LaunchFromTube[];
extern const char _vt$9ArenaStun[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L03_0D9F60(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->arenaPlayAnim, _vt$13ArenaPlayAnim);
    InitState(&self->tyranoidJeer, _vt$13Tyranoid_Jeer);
    InitState(&self->tyranoidFlinch, _vt$15Tyranoid_Flinch);
    InitState(&self->arenaSwarm, _vt$10ArenaSwarm);
    InitState(&self->arenaMelee, _vt$10ArenaMelee);
    InitState(&self->tyranoidRollAttack, _vt$19Tyranoid_RollAttack);
    InitState(&self->tyranoidSuperRollAttack, _vt$24Tyranoid_SuperRollAttack);
    InitState(&self->tyranoidDeath, _vt$14Tyranoid_Death);
    InitState(&self->arenaGetHit, _vt$11ArenaGetHit);
    InitState(&self->tyranoidPorked, _vt$15Tyranoid_Porked);
    InitState(&self->arenaPathFollow, _vt$15ArenaPathFollow);
    InitState(&self->arenaEnterPrison, _vt$16ArenaEnterPrison);
    InitState(&self->arenaEnterCafeteria, _vt$19ArenaEnterCafeteria);
    InitState(&self->arenaEnterYard, _vt$14ArenaEnterYard);
    InitState(&self->arenaEnterShower, _vt$16ArenaEnterShower);
    InitState(&self->tyranoidLaunchFromTube, _vt$23Tyranoid_LaunchFromTube);
    InitState(&self->arenaStun, _vt$9ArenaStun);
    return self;
}
