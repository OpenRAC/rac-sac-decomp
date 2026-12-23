/* func_L15_0E8028 -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the high stakes henchbot: its state machine and
 * the object of every state it can be in.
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
    State basicIdle;                        /* 0x014 */
    char pad_20[0x4];
    State goToTarget;                       /* 0x024 */
    char pad_30[0x20];
    State turn;                             /* 0x050 */
    char pad_5C[0x14];
    State bite;                             /* 0x070 */
    char pad_7C[0xC];
    State death;                            /* 0x088 */
    State plaque;                           /* 0x094 */
    char pad_A0[0x38];
    State runCard;                          /* 0x0D8 */
    char pad_E4[0x38];
    State biteClank;                        /* 0x11C */
    char pad_128[0x8];
    State getHit;                           /* 0x130 */
    char pad_13C[0xC];
    State getHit2;                          /* 0x148 */
    char pad_154[0xC];
    State stuck;                            /* 0x160 */
    char pad_16C[0x10];
    State enterTable;                       /* 0x17C */
} EnemyStateData;

extern const char _vt$5State[];
extern const char _vt$9BasicIdle[];
extern const char _vt$29HenchbotHighStakes_GoToTarget[];
extern const char _vt$23HenchbotHighStakes_Turn[];
extern const char _vt$23HenchbotHighStakes_Bite[];
extern const char _vt$24HenchbotHighStakes_Death[];
extern const char _vt$25HenchbotHighStakes_Plaque[];
extern const char _vt$26HenchbotHighStakes_RunCard[];
extern const char _vt$28HenchbotHighStakes_BiteClank[];
extern const char _vt$11BasicGetHit[];
extern const char _vt$13HenchbotStuck[];
extern const char _vt$17ArenaGBEnterTable[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

EnemyStateData *func_L15_0E8028(EnemyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->basicIdle, _vt$9BasicIdle);
    InitState(&self->goToTarget, _vt$29HenchbotHighStakes_GoToTarget);
    InitState(&self->turn, _vt$23HenchbotHighStakes_Turn);
    InitState(&self->bite, _vt$23HenchbotHighStakes_Bite);
    InitState(&self->death, _vt$24HenchbotHighStakes_Death);
    InitState(&self->plaque, _vt$25HenchbotHighStakes_Plaque);
    InitState(&self->runCard, _vt$26HenchbotHighStakes_RunCard);
    InitState(&self->biteClank, _vt$28HenchbotHighStakes_BiteClank);
    InitState(&self->getHit, _vt$11BasicGetHit);
    InitState(&self->getHit2, _vt$11BasicGetHit);
    InitState(&self->stuck, _vt$13HenchbotStuck);
    InitState(&self->enterTable, _vt$17ArenaGBEnterTable);
    return self;
}
