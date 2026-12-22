/* func_L03_0C1AA8 -- 468 bytes.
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
    State arenaSwarm;                       /* 0x0A0 */
    char pad_AC[0x18];
    State arenaAmoeboidSmallMelee;          /* 0x0C4 */
    char pad_D0[0x10];
    State arenaAmoeboidSmallSpewed;         /* 0x0E0 */
    char pad_EC[0x4];
    State arenaAmoeboidSmallBudded;         /* 0x0F0 */
    char pad_FC[0x4];
    State arenaAmoeboidSmallDeath;          /* 0x100 */
    char pad_10C[0xC];
    State arenaGetHit;                      /* 0x118 */
    char pad_124[0xC];
    State arenaGetHit2;                     /* 0x130 */
    char pad_13C[0xC];
    State arenaPorked;                      /* 0x148 */
    char pad_154[0x8];
    State arenaEnterPrison;                 /* 0x15C */
    char pad_168[0x20];
    State arenaEnterCafeteria;              /* 0x188 */
    char pad_194[0x20];
    State arenaEnterYard;                   /* 0x1B4 */
    char pad_1C0[0x20];
    State arenaEnterShower;                 /* 0x1E0 */
    char pad_1EC[0x20];
    State amoeboidSmallLaunchFromTube;      /* 0x20C */
    char pad_218[0x4];
    State arenaStun;                        /* 0x21C */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$13ArenaPlayAnim[];
extern const char _vt$10ArenaSwarm[];
extern const char _vt$24ArenaAmoeboidSmall_Melee[];
extern const char _vt$25ArenaAmoeboidSmall_Spewed[];
extern const char _vt$25ArenaAmoeboidSmall_Budded[];
extern const char _vt$24ArenaAmoeboidSmall_Death[];
extern const char _vt$11ArenaGetHit[];
extern const char _vt$11ArenaPorked[];
extern const char _vt$16ArenaEnterPrison[];
extern const char _vt$19ArenaEnterCafeteria[];
extern const char _vt$14ArenaEnterYard[];
extern const char _vt$16ArenaEnterShower[];
extern const char _vt$28AmoeboidSmall_LaunchFromTube[];
extern const char _vt$9ArenaStun[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L03_0C1AA8(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->arenaPlayAnim, _vt$13ArenaPlayAnim);
    InitState(&self->arenaSwarm, _vt$10ArenaSwarm);
    InitState(&self->arenaAmoeboidSmallMelee, _vt$24ArenaAmoeboidSmall_Melee);
    InitState(&self->arenaAmoeboidSmallSpewed, _vt$25ArenaAmoeboidSmall_Spewed);
    InitState(&self->arenaAmoeboidSmallBudded, _vt$25ArenaAmoeboidSmall_Budded);
    InitState(&self->arenaAmoeboidSmallDeath, _vt$24ArenaAmoeboidSmall_Death);
    InitState(&self->arenaGetHit, _vt$11ArenaGetHit);
    InitState(&self->arenaGetHit2, _vt$11ArenaGetHit);
    InitState(&self->arenaPorked, _vt$11ArenaPorked);
    InitState(&self->arenaEnterPrison, _vt$16ArenaEnterPrison);
    InitState(&self->arenaEnterCafeteria, _vt$19ArenaEnterCafeteria);
    InitState(&self->arenaEnterYard, _vt$14ArenaEnterYard);
    InitState(&self->arenaEnterShower, _vt$16ArenaEnterShower);
    InitState(&self->amoeboidSmallLaunchFromTube, _vt$28AmoeboidSmall_LaunchFromTube);
    InitState(&self->arenaStun, _vt$9ArenaStun);
    return self;
}
