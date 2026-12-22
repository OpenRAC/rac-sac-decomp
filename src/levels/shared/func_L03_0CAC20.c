/* func_L03_0CAC20 -- 616 bytes.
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
    State maceGladiatorPlayAnim;            /* 0x08C */
    char pad_98[0x8];
    State maceGladiatorPlayAnim2;           /* 0x0A0 */
    char pad_AC[0x8];
    State arenaMeleeEtiquette;              /* 0x0B4 */
    char pad_C0[0x4C];
    State arenaPlayAnim;                    /* 0x10C */
    char pad_118[0x8];
    State arenaMelee;                       /* 0x120 */
    char pad_12C[0x10];
    State maceGladiatorSlam;                /* 0x13C */
    char pad_148[0x10];
    State maceGladiatorSuperSlam;           /* 0x158 */
    char pad_164[0x10];
    State maceGladiatorJumpSlam;            /* 0x174 */
    char pad_180[0x20];
    State maceGladiatorChargeSlam;          /* 0x1A0 */
    char pad_1AC[0x18];
    State maceGladiatorDeath;               /* 0x1C4 */
    char pad_1D0[0xC];
    State arenaGetHit;                      /* 0x1DC */
    char pad_1E8[0xC];
    State arenaGetHit2;                     /* 0x1F4 */
    char pad_200[0xC];
    State maceGladiatorPorked;              /* 0x20C */
    char pad_218[0x8];
    State arenaGetHit3;                     /* 0x220 */
    char pad_22C[0xC];
    State arenaPathFollow;                  /* 0x238 */
    char pad_244[0x18];
    State arenaEnterPrison;                 /* 0x25C */
    char pad_268[0x20];
    State arenaEnterCafeteria;              /* 0x288 */
    char pad_294[0x20];
    State arenaEnterYard;                   /* 0x2B4 */
    char pad_2C0[0x20];
    State arenaEnterShower;                 /* 0x2E0 */
    char pad_2EC[0x20];
    State arenaStun;                        /* 0x30C */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$22MaceGladiator_PlayAnim[];
extern const char _vt$19ArenaMeleeEtiquette[];
extern const char _vt$13ArenaPlayAnim[];
extern const char _vt$10ArenaMelee[];
extern const char _vt$18MaceGladiator_Slam[];
extern const char _vt$23MaceGladiator_SuperSlam[];
extern const char _vt$22MaceGladiator_JumpSlam[];
extern const char _vt$24MaceGladiator_ChargeSlam[];
extern const char _vt$19MaceGladiator_Death[];
extern const char _vt$11ArenaGetHit[];
extern const char _vt$20MaceGladiator_Porked[];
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

EnemyStateData *func_L03_0CAC20(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->maceGladiatorPlayAnim, _vt$22MaceGladiator_PlayAnim);
    InitState(&self->maceGladiatorPlayAnim2, _vt$22MaceGladiator_PlayAnim);
    InitState(&self->arenaMeleeEtiquette, _vt$19ArenaMeleeEtiquette);
    InitState(&self->arenaPlayAnim, _vt$13ArenaPlayAnim);
    InitState(&self->arenaMelee, _vt$10ArenaMelee);
    InitState(&self->maceGladiatorSlam, _vt$18MaceGladiator_Slam);
    InitState(&self->maceGladiatorSuperSlam, _vt$23MaceGladiator_SuperSlam);
    InitState(&self->maceGladiatorJumpSlam, _vt$22MaceGladiator_JumpSlam);
    InitState(&self->maceGladiatorChargeSlam, _vt$24MaceGladiator_ChargeSlam);
    InitState(&self->maceGladiatorDeath, _vt$19MaceGladiator_Death);
    InitState(&self->arenaGetHit, _vt$11ArenaGetHit);
    InitState(&self->arenaGetHit2, _vt$11ArenaGetHit);
    InitState(&self->maceGladiatorPorked, _vt$20MaceGladiator_Porked);
    InitState(&self->arenaGetHit3, _vt$11ArenaGetHit);
    InitState(&self->arenaPathFollow, _vt$15ArenaPathFollow);
    InitState(&self->arenaEnterPrison, _vt$16ArenaEnterPrison);
    InitState(&self->arenaEnterCafeteria, _vt$19ArenaEnterCafeteria);
    InitState(&self->arenaEnterYard, _vt$14ArenaEnterYard);
    InitState(&self->arenaEnterShower, _vt$16ArenaEnterShower);
    InitState(&self->arenaStun, _vt$9ArenaStun);
    return self;
}
