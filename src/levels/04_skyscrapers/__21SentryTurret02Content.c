/* __21SentryTurret02Content -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of a sentry turret: its state machine and the object of
 * every state it can be in. The vtable of every state is written twice, first that of
 * the base class.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    int f0;                     /* 0x00 */
    int f4;                     /* 0x04 */
    const void *vtbl;           /* 0x08 */
} State;

typedef struct AnimConfig {
    int f0;                     /* 0x00 */
    int f4;                     /* 0x04 */
    int f8;                     /* 0x08 */
    float rate;                 /* 0x0C */
} AnimConfig;

typedef struct SentryTurret02Content {
    char pad_00[0x4];
    const void *vtbl;           /* 0x04 */
    char pad_08[0x8];
    StateMachine machine;       /* 0x10 */
    State inactive;             /* 0x24 */
    char pad_30[0x8];
    State attack;               /* 0x38 */
    char pad_44[0x8];
    State wait;                 /* 0x4C */
    char pad_58[0xC];
    State playAnim;             /* 0x64 */
    char pad_70[0x8];
    State turn;                 /* 0x78 */
    char pad_84[0x14];
    AnimConfig config_98;       /* 0x98 */
    char pad_A8[0x24];
    AnimConfig config_CC;       /* 0xCC */
    char pad_DC[0x1C];
    int f_F8;                   /* 0xF8 */
} SentryTurret02Content;

extern const char _vt$5State[];
extern const char _vt$12EnemyContent[];
extern const char _vt$22SentryTurret02Inactive[];
extern const char _vt$20SentryTurret02Attack[];
extern const char _vt$18SentryTurret02Wait[];
extern const char _vt$13BasicPlayAnim[];
extern const char _vt$18SentryTurret02Turn[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

static __inline__ void InitConfig(AnimConfig *self)
{
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 0;
    self->rate = 1.0f;
}

SentryTurret02Content *__21SentryTurret02Content(SentryTurret02Content *self)
{
    self->vtbl = _vt$12EnemyContent;
    __12StateMachine(&self->machine);
    InitState(&self->inactive, _vt$22SentryTurret02Inactive);
    InitState(&self->attack, _vt$20SentryTurret02Attack);
    InitState(&self->wait, _vt$18SentryTurret02Wait);
    InitState(&self->playAnim, _vt$13BasicPlayAnim);
    InitState(&self->turn, _vt$18SentryTurret02Turn);
    InitConfig(&self->config_98);
    InitConfig(&self->config_CC);
    self->f_F8 = 0;
    return self;
}
