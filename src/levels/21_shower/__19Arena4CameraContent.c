/* __19Arena4CameraContent -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the arena camera: its state machine and the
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

typedef struct Arena4CameraContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x4];
    int f0C;                                /* 0x00C */
    char pad_10[0x160];
    StateMachine machine;                   /* 0x170 */
    State idle;                             /* 0x184 */
    State patrol;                           /* 0x190 */
    char pad_19C[0x8];
    State returnHome;                       /* 0x1A4 */
    State respawn;                          /* 0x1B0 */
} Arena4CameraContent;

extern const char _vt$5State[];
extern const char _vt$19Arena4CameraContent[];
extern const char _vt$17Arena4Camera_Idle[];
extern const char _vt$19Arena4Camera_Patrol[];
extern const char _vt$23Arena4Camera_ReturnHome[];
extern const char _vt$20Arena4Camera_Respawn[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

Arena4CameraContent *__19Arena4CameraContent(Arena4CameraContent *self)
{
    self->vtbl = _vt$19Arena4CameraContent;
    self->f0C = 0;
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$17Arena4Camera_Idle);
    InitState(&self->patrol, _vt$19Arena4Camera_Patrol);
    InitState(&self->returnHome, _vt$23Arena4Camera_ReturnHome);
    InitState(&self->respawn, _vt$20Arena4Camera_Respawn);
    return self;
}
