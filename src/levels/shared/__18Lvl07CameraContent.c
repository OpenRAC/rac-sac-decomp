/* __18Lvl07CameraContent -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the camera: its state machine and the object of
 * every state it can be in.  The vtable of each state is first set to the one
 * of the base class, then to its own.  The
 * result of the state machine constructor is not used.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    int field_00;
    int field_04;
    const void *vtbl;       /* 0x08 */
} State;

typedef struct Lvl07CameraContent {
    int field_00;
    const void *vtbl;       /* 0x004 */
    char pad_08[0x1C];
    int field_24;           /* 0x024 */
    char pad_28[0x164];
    StateMachine machine;   /* 0x18C */
    State idle;             /* 0x1A0 */
    State patrol;           /* 0x1AC */
    char pad_1B8[0x8];
    State capturedClank;    /* 0x1C0 */
} Lvl07CameraContent;

extern const char _vt$5State[];
extern const char _vt$18Lvl07CameraContent[];
extern const char _vt$16Lvl07Camera_Idle[];
extern const char _vt$18Lvl07Camera_Patrol[];
extern const char _vt$25Lvl07Camera_CapturedClank[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->field_00 = 0;
    self->field_04 = 0;
    self->vtbl = vtbl;
}

Lvl07CameraContent *__18Lvl07CameraContent(Lvl07CameraContent *self)
{
    self->field_24 = 0;
    self->vtbl = _vt$18Lvl07CameraContent;
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$16Lvl07Camera_Idle);
    InitState(&self->patrol, _vt$18Lvl07Camera_Patrol);
    InitState(&self->capturedClank, _vt$25Lvl07Camera_CapturedClank);
    return self;
}
