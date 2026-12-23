/* func_L11_0EE510 -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of Jack and his henchbot: the object of every state
 * they can be in and the state machine.
 */

struct State;
struct Moby;

typedef struct StateMachine {
    struct State *first;            /* 0x00 */
    struct State *current;          /* 0x04 */
    struct State *previous;         /* 0x08 */
    void *owner;                    /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    int f0;                         /* 0x00 */
    int f4;                         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct SwitchState {
    State base;                     /* 0x00 */
    unsigned char enabled;          /* 0x0C */
} SwitchState;

typedef struct CardShootState {
    State base;                     /* 0x00 */
    unsigned char active;           /* 0x0C */
    int count;                      /* 0x10 */
} CardShootState;

typedef struct JackContent {
    SwitchState henchbotIdle;       /* 0x00 */
    char pad_10[4];
    State jackIdle;                 /* 0x14 */
    State inactive;                 /* 0x20 */
    State hatThrow;                 /* 0x2C */
    CardShootState cardShoot;       /* 0x38 */
    SwitchState reposition;         /* 0x4C */
    State bombLaunch;               /* 0x5C */
    State henchbotLaunch;           /* 0x68 */
    State missileLaunch;            /* 0x74 */
    State getHit;                   /* 0x80 */
    char pad_8C[0xC];
    State death;                    /* 0x98 */
    char pad_A4[0xC];
    StateMachine machine;           /* 0xB0 */
} JackContent;

extern const char _vt$5State[];
extern const char _vt$16JackHenchbotIdle[];
extern const char _vt$8JackIdle[];
extern const char _vt$8Inactive[];
extern const char _vt$8HatThrow[];
extern const char _vt$9CardShoot[];
extern const char _vt$15JOAT_Reposition[];
extern const char _vt$10BombLaunch[];
extern const char _vt$18JackHenchbotLaunch[];
extern const char _vt$13MissileLaunch[];
extern const char _vt$10JackGetHit[];
extern const char _vt$9JackDeath[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

static __inline__ void InitSwitchState(SwitchState *self, const void *vtbl)
{
    InitState(&self->base, vtbl);
    self->enabled = 1;
}

static __inline__ void InitCardShoot(CardShootState *self)
{
    InitState(&self->base, _vt$9CardShoot);
    self->count = 0;
    self->active = 0;
}

JackContent *func_L11_0EE510(JackContent *self)
{
    InitSwitchState(&self->henchbotIdle, _vt$16JackHenchbotIdle);
    InitState(&self->jackIdle, _vt$8JackIdle);
    InitState(&self->inactive, _vt$8Inactive);
    InitState(&self->hatThrow, _vt$8HatThrow);
    InitCardShoot(&self->cardShoot);
    InitSwitchState(&self->reposition, _vt$15JOAT_Reposition);
    InitState(&self->bombLaunch, _vt$10BombLaunch);
    InitState(&self->henchbotLaunch, _vt$18JackHenchbotLaunch);
    InitState(&self->missileLaunch, _vt$13MissileLaunch);
    InitState(&self->getHit, _vt$10JackGetHit);
    InitState(&self->death, _vt$9JackDeath);
    __12StateMachine(&self->machine);
    return self;
}
