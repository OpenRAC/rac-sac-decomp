/* func_L03_0BE980 -- 596 bytes.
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
    State arenaAmoeboidRoar;                /* 0x0A0 */
    char pad_AC[0x8];
    State arenaMelee;                       /* 0x0B4 */
    char pad_C0[0x10];
    State arenaAmoeboidSpewBaby;            /* 0x0D0 */
    char pad_DC[0x20];
    State arenaAmoeboidBud;                 /* 0x0FC */
    char pad_108[0x14];
    State arenaAmoeboidBud2;                /* 0x11C */
    char pad_128[0x14];
    State arenaMoveAndFight;                /* 0x13C */
    char pad_148[0x78];
    State arenaPursue;                      /* 0x1C0 */
    char pad_1CC[0xC];
    State arenaAmoeboidRetreat;             /* 0x1D8 */
    char pad_1E4[0xC];
    State arenaAmoeboidDeath;               /* 0x1F0 */
    char pad_1FC[0xC];
    State arenaGetHit;                      /* 0x208 */
    char pad_214[0xC];
    State arenaGetHit2;                     /* 0x220 */
    char pad_22C[0xC];
    State arenaAmoeboidPorked;              /* 0x238 */
    char pad_244[0x8];
    State arenaPathFollow;                  /* 0x24C */
    char pad_258[0x18];
    State arenaEnterPrison;                 /* 0x270 */
    char pad_27C[0x20];
    State arenaEnterCafeteria;              /* 0x29C */
    char pad_2A8[0x20];
    State arenaEnterYard;                   /* 0x2C8 */
    char pad_2D4[0x20];
    State arenaEnterShower;                 /* 0x2F4 */
    char pad_300[0x20];
    State arenaStun;                        /* 0x320 */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$13ArenaPlayAnim[];
extern const char _vt$18ArenaAmoeboid_Roar[];
extern const char _vt$10ArenaMelee[];
extern const char _vt$22ArenaAmoeboid_SpewBaby[];
extern const char _vt$17ArenaAmoeboid_Bud[];
extern const char _vt$17ArenaMoveAndFight[];
extern const char _vt$11ArenaPursue[];
extern const char _vt$21ArenaAmoeboid_Retreat[];
extern const char _vt$19ArenaAmoeboid_Death[];
extern const char _vt$11ArenaGetHit[];
extern const char _vt$19ArenaAmoeboidPorked[];
extern const char _vt$15ArenaPathFollow[];
extern const char _vt$16ArenaEnterPrison[];
extern const char _vt$19ArenaEnterCafeteria[];
extern const char _vt$14ArenaEnterYard[];
extern const char _vt$16ArenaEnterShower[];
extern const char _vt$9ArenaStun[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L03_0BE980(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->arenaPlayAnim, _vt$13ArenaPlayAnim);
    InitState(&self->arenaAmoeboidRoar, _vt$18ArenaAmoeboid_Roar);
    InitState(&self->arenaMelee, _vt$10ArenaMelee);
    InitState(&self->arenaAmoeboidSpewBaby, _vt$22ArenaAmoeboid_SpewBaby);
    InitState(&self->arenaAmoeboidBud, _vt$17ArenaAmoeboid_Bud);
    InitState(&self->arenaAmoeboidBud2, _vt$17ArenaAmoeboid_Bud);
    InitState(&self->arenaMoveAndFight, _vt$17ArenaMoveAndFight);
    InitState(&self->arenaPursue, _vt$11ArenaPursue);
    InitState(&self->arenaAmoeboidRetreat, _vt$21ArenaAmoeboid_Retreat);
    InitState(&self->arenaAmoeboidDeath, _vt$19ArenaAmoeboid_Death);
    InitState(&self->arenaGetHit, _vt$11ArenaGetHit);
    InitState(&self->arenaGetHit2, _vt$11ArenaGetHit);
    InitState(&self->arenaAmoeboidPorked, _vt$19ArenaAmoeboidPorked);
    InitState(&self->arenaPathFollow, _vt$15ArenaPathFollow);
    InitState(&self->arenaEnterPrison, _vt$16ArenaEnterPrison);
    InitState(&self->arenaEnterCafeteria, _vt$19ArenaEnterCafeteria);
    InitState(&self->arenaEnterYard, _vt$14ArenaEnterYard);
    InitState(&self->arenaEnterShower, _vt$16ArenaEnterShower);
    InitState(&self->arenaStun, _vt$9ArenaStun);
    return self;
}
