/* func_L29_10D110 -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the spider robot: its state machine and the
 * object of every state it can be in.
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

/* The dying state also remembers what it has already done. */
typedef struct DeathState {
    State base;                             /* 0x00 */
    char pad_0C[0x4];
    unsigned char unk_10;                   /* 0x10 */
    unsigned char unk_11;                   /* 0x11 */
} DeathState;

typedef struct SpiderBotStateData {
    StateMachine machine;                   /* 0x00 */
    State idle;                             /* 0x14 */
    char pad_20[0x4];
    State fireShot;                         /* 0x24 */
    char pad_30[0xC];
    DeathState death;                       /* 0x3C */
    State getHit;                           /* 0x50 */
    char pad_5C[0x8];
    State hypnotized;                       /* 0x64 */
} SpiderBotStateData;

extern const char _vt$5State[];
extern const char _vt$14SpiderBot_Idle[];
extern const char _vt$18SpiderBot_FireShot[];
extern const char _vt$15SpiderBot_Death[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$10Hypnotized[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

static __inline__ void InitDeathState(DeathState *self)
{
    InitState(&self->base, _vt$15SpiderBot_Death);
    self->unk_10 = 0;
    self->unk_11 = 0;
}

SpiderBotStateData *func_L29_10D110(SpiderBotStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$14SpiderBot_Idle);
    InitState(&self->fireShot, _vt$18SpiderBot_FireShot);
    InitDeathState(&self->death);
    InitState(&self->getHit, _vt$17ReallyBasicGetHit);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    return self;
}
