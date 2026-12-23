/* func_L03_102BF0 -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the pig: its state machine and the object of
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

typedef struct PiggyStateData {
    StateMachine machine;                   /* 0x000 */
    char pad_14[0x78];
    State wander;                           /* 0x08C */
    char pad_98[0x8];
    State playAnim1;                        /* 0x0A0 */
    char pad_AC[0x8];
    State playAnim2;                        /* 0x0B4 */
    char pad_C0[0x8];
    State playAnim3;                        /* 0x0C8 */
    char pad_D4[0x8];
    State explode;                          /* 0x0DC */
    char pad_E8[0x4];
    State revert;                           /* 0x0EC */
    char pad_F8[0x4];
    State chase;                            /* 0x0FC */
    char pad_108[0x4];
    State bite;                             /* 0x10C */
} PiggyStateData;

extern const char _vt$5State[];
extern const char _vt$12Piggy_Wander[];
extern const char _vt$14Piggy_PlayAnim[];
extern const char _vt$13Piggy_Explode[];
extern const char _vt$12Piggy_Revert[];
extern const char _vt$11Piggy_Chase[];
extern const char _vt$10Piggy_Bite[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

PiggyStateData *func_L03_102BF0(PiggyStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->wander, _vt$12Piggy_Wander);
    InitState(&self->playAnim1, _vt$14Piggy_PlayAnim);
    InitState(&self->playAnim2, _vt$14Piggy_PlayAnim);
    InitState(&self->playAnim3, _vt$14Piggy_PlayAnim);
    InitState(&self->explode, _vt$13Piggy_Explode);
    InitState(&self->revert, _vt$12Piggy_Revert);
    InitState(&self->chase, _vt$11Piggy_Chase);
    InitState(&self->bite, _vt$10Piggy_Bite);
    return self;
}
