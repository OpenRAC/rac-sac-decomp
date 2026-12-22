/* func_L03_0D4BA8 -- 624 bytes.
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
    State arenaSpiderBotCelebrate;          /* 0x0A0 */
    char pad_AC[0x8];
    State arenaSpiderBotFrustrated;         /* 0x0B4 */
    char pad_C0[0x8];
    State arenaMelee;                       /* 0x0C8 */
    char pad_D4[0x10];
    State arenaPursue;                      /* 0x0E4 */
    char pad_F0[0xC];
    State spiderBotRetreat;                 /* 0x0FC */
    char pad_108[0xC];
    State arenaSpiderBotFireShot;           /* 0x114 */
    char pad_120[0x14];
    State spiderBotFireChargeShot;          /* 0x134 */
    char pad_140[0x18];
    State spiderBotFireLaserShot;           /* 0x158 */
    char pad_164[0x18];
    State spiderBotRushAttack;              /* 0x17C */
    char pad_188[0x18];
    State arenaMoveAndFight;                /* 0x1A0 */
    char pad_1AC[0x78];
    State arenaSpiderBotDeath;              /* 0x224 */
    char pad_230[0xC];
    State spiderBotPorked;                  /* 0x23C */
    char pad_248[0x8];
    State arenaGetHit;                      /* 0x250 */
    char pad_25C[0xC];
    State arenaGetHit2;                     /* 0x268 */
    char pad_274[0xC];
    State arenaPathFollow;                  /* 0x280 */
    char pad_28C[0x18];
    State arenaEnterPrison;                 /* 0x2A4 */
    char pad_2B0[0x20];
    State arenaEnterCafeteria;              /* 0x2D0 */
    char pad_2DC[0x20];
    State arenaEnterYard;                   /* 0x2FC */
    char pad_308[0x20];
    State arenaStun;                        /* 0x328 */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$13ArenaPlayAnim[];
extern const char _vt$24ArenaSpiderBot_Celebrate[];
extern const char _vt$25ArenaSpiderBot_Frustrated[];
extern const char _vt$10ArenaMelee[];
extern const char _vt$11ArenaPursue[];
extern const char _vt$17SpiderBot_Retreat[];
extern const char _vt$23ArenaSpiderBot_FireShot[];
extern const char _vt$24SpiderBot_FireChargeShot[];
extern const char _vt$23SpiderBot_FireLaserShot[];
extern const char _vt$20SpiderBot_RushAttack[];
extern const char _vt$17ArenaMoveAndFight[];
extern const char _vt$20ArenaSpiderBot_Death[];
extern const char _vt$16SpiderBot_Porked[];
extern const char _vt$11ArenaGetHit[];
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

EnemyStateData *func_L03_0D4BA8(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->arenaPlayAnim, _vt$13ArenaPlayAnim);
    InitState(&self->arenaSpiderBotCelebrate, _vt$24ArenaSpiderBot_Celebrate);
    InitState(&self->arenaSpiderBotFrustrated, _vt$25ArenaSpiderBot_Frustrated);
    InitState(&self->arenaMelee, _vt$10ArenaMelee);
    InitState(&self->arenaPursue, _vt$11ArenaPursue);
    InitState(&self->spiderBotRetreat, _vt$17SpiderBot_Retreat);
    InitState(&self->arenaSpiderBotFireShot, _vt$23ArenaSpiderBot_FireShot);
    InitState(&self->spiderBotFireChargeShot, _vt$24SpiderBot_FireChargeShot);
    InitState(&self->spiderBotFireLaserShot, _vt$23SpiderBot_FireLaserShot);
    InitState(&self->spiderBotRushAttack, _vt$20SpiderBot_RushAttack);
    InitState(&self->arenaMoveAndFight, _vt$17ArenaMoveAndFight);
    InitState(&self->arenaSpiderBotDeath, _vt$20ArenaSpiderBot_Death);
    InitState(&self->spiderBotPorked, _vt$16SpiderBot_Porked);
    InitState(&self->arenaGetHit, _vt$11ArenaGetHit);
    InitState(&self->arenaGetHit2, _vt$11ArenaGetHit);
    InitState(&self->arenaPathFollow, _vt$15ArenaPathFollow);
    InitState(&self->arenaEnterPrison, _vt$16ArenaEnterPrison);
    InitState(&self->arenaEnterCafeteria, _vt$19ArenaEnterCafeteria);
    InitState(&self->arenaEnterYard, _vt$14ArenaEnterYard);
    InitState(&self->arenaStun, _vt$9ArenaStun);
    return self;
}
