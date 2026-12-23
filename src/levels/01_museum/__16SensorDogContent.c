/* __16SensorDogContent -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the sensor dog: its state machine, its animation
 * blend and the object of every state it can be in.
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

typedef struct BlendTimer {
    float field_00;                         /* 0x00 */
    float field_04;                         /* 0x04 */
    float field_08;                         /* 0x08 */
    float rate;                             /* 0x0C */
} BlendTimer;

typedef struct SensorDogContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x04 */
    char pad_08[0x7C];
    StateMachine machine;                   /* 0x84 */
    char pad_98[0xD4];
    BlendTimer timer;                       /* 0x16C */
    char pad_17C[0x10];
    int field_18C;                          /* 0x18C */
    State idle;                             /* 0x190 */
    State chase;                            /* 0x19C */
    State attack;                           /* 0x1A8 */
    State lunge;                            /* 0x1B4 */
    State correct;                          /* 0x1C0 */
    State death;                            /* 0x1CC */
    State intro;                            /* 0x1D8 */
    State getHit;                           /* 0x1E4 */
    State jumpDown;                         /* 0x1F0 */
    State trap;                             /* 0x1FC */
    char pad_208[0x8];
    State hypnotized;                       /* 0x210 */
    char pad_21C[0xC];
    State knockback;                        /* 0x228 */
} SensorDogContent;

extern const char _vt$5State[];
extern const char _vt$16SensorDogContent[];
extern const char _vt$19SensorDogState_Idle[];
extern const char _vt$20SensorDogState_Chase[];
extern const char _vt$21SensorDogState_Attack[];
extern const char _vt$20SensorDogState_Lunge[];
extern const char _vt$22SensorDogState_Correct[];
extern const char _vt$20SensorDogState_Death[];
extern const char _vt$20SensorDogState_Intro[];
extern const char _vt$21SensorDogState_GetHit[];
extern const char _vt$23SensorDogState_JumpDown[];
extern const char _vt$13SensorDogTrap[];
extern const char _vt$10Hypnotized[];
extern const char _vt$17KnucklesKnockback[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitTimer(BlendTimer *self)
{
    self->field_00 = 0.0f;
    self->field_04 = 0.0f;
    self->field_08 = 0.0f;
    self->rate = 1.0f;
}

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

SensorDogContent *__16SensorDogContent(SensorDogContent *self)
{
    self->vtbl = _vt$16SensorDogContent;
    __12StateMachine(&self->machine);
    InitTimer(&self->timer);
    self->field_18C = 0;
    InitState(&self->idle, _vt$19SensorDogState_Idle);
    InitState(&self->chase, _vt$20SensorDogState_Chase);
    InitState(&self->attack, _vt$21SensorDogState_Attack);
    InitState(&self->lunge, _vt$20SensorDogState_Lunge);
    InitState(&self->correct, _vt$22SensorDogState_Correct);
    InitState(&self->death, _vt$20SensorDogState_Death);
    InitState(&self->intro, _vt$20SensorDogState_Intro);
    InitState(&self->getHit, _vt$21SensorDogState_GetHit);
    InitState(&self->jumpDown, _vt$23SensorDogState_JumpDown);
    InitState(&self->trap, _vt$13SensorDogTrap);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->knockback, _vt$17KnucklesKnockback);
    return self;
}
