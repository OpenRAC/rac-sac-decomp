/* func_L03_0D0F48 -- 552 bytes.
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
    State reaperBeastRoar;                  /* 0x0A0 */
    char pad_AC[0x8];
    State reaperBeastTaunt;                 /* 0x0B4 */
    char pad_C0[0xC];
    State arenaMelee;                       /* 0x0CC */
    char pad_D8[0x10];
    State arenaPursue;                      /* 0x0E8 */
    char pad_F4[0xC];
    State reaperBeastRetreat;               /* 0x100 */
    char pad_10C[0xC];
    State reaperBeastFireSpikes;            /* 0x118 */
    char pad_124[0x14];
    State reaperBeastSuperVomit;            /* 0x138 */
    char pad_144[0x14];
    State arenaMoveAndFight;                /* 0x158 */
    char pad_164[0x78];
    State arenaGetHit;                      /* 0x1DC */
    char pad_1E8[0xC];
    State arenaGetHit2;                     /* 0x1F4 */
    char pad_200[0xC];
    State reaperBeastDeath;                 /* 0x20C */
    char pad_218[0xC];
    State reaperBeastPorked;                /* 0x224 */
    char pad_230[0x8];
    State arenaPathFollow;                  /* 0x238 */
    char pad_244[0x18];
    State arenaEnterPrison;                 /* 0x25C */
    char pad_268[0x20];
    State arenaEnterCafeteria;              /* 0x288 */
    char pad_294[0x20];
    State arenaEnterYard;                   /* 0x2B4 */
    char pad_2C0[0x20];
    State arenaStun;                        /* 0x2E0 */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$13ArenaPlayAnim[];
extern const char _vt$16ReaperBeast_Roar[];
extern const char _vt$17ReaperBeast_Taunt[];
extern const char _vt$10ArenaMelee[];
extern const char _vt$11ArenaPursue[];
extern const char _vt$19ReaperBeast_Retreat[];
extern const char _vt$22ReaperBeast_FireSpikes[];
extern const char _vt$22ReaperBeast_SuperVomit[];
extern const char _vt$17ArenaMoveAndFight[];
extern const char _vt$11ArenaGetHit[];
extern const char _vt$17ReaperBeast_Death[];
extern const char _vt$18ReaperBeast_Porked[];
extern const char _vt$15ArenaPathFollow[];
extern const char _vt$16ArenaEnterPrison[];
extern const char _vt$19ArenaEnterCafeteria[];
extern const char _vt$14ArenaEnterYard[];
extern const char _vt$9ArenaStun[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L03_0D0F48(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->arenaPlayAnim, _vt$13ArenaPlayAnim);
    InitState(&self->reaperBeastRoar, _vt$16ReaperBeast_Roar);
    InitState(&self->reaperBeastTaunt, _vt$17ReaperBeast_Taunt);
    InitState(&self->arenaMelee, _vt$10ArenaMelee);
    InitState(&self->arenaPursue, _vt$11ArenaPursue);
    InitState(&self->reaperBeastRetreat, _vt$19ReaperBeast_Retreat);
    InitState(&self->reaperBeastFireSpikes, _vt$22ReaperBeast_FireSpikes);
    InitState(&self->reaperBeastSuperVomit, _vt$22ReaperBeast_SuperVomit);
    InitState(&self->arenaMoveAndFight, _vt$17ArenaMoveAndFight);
    InitState(&self->arenaGetHit, _vt$11ArenaGetHit);
    InitState(&self->arenaGetHit2, _vt$11ArenaGetHit);
    InitState(&self->reaperBeastDeath, _vt$17ReaperBeast_Death);
    InitState(&self->reaperBeastPorked, _vt$18ReaperBeast_Porked);
    InitState(&self->arenaPathFollow, _vt$15ArenaPathFollow);
    InitState(&self->arenaEnterPrison, _vt$16ArenaEnterPrison);
    InitState(&self->arenaEnterCafeteria, _vt$19ArenaEnterCafeteria);
    InitState(&self->arenaEnterYard, _vt$14ArenaEnterYard);
    InitState(&self->arenaStun, _vt$9ArenaStun);
    return self;
}
