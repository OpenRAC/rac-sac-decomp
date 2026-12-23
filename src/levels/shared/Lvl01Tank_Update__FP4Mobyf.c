/* Lvl01Tank_Update__FP4Mobyf -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the state machine of the tank, scrolls its tracks with its speed, fades the
 * tank near the camera unless it is in its last state, and breaks what it touches.
 */

typedef struct Moby Moby;

typedef struct State {
    char pad_00[0x50];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct TankParams {
    char pad_00[0x1C];
    float speed;                    /* 0x1C */
} TankParams;

typedef struct TankState {
    char pad_00[0x20];
    StateMachine machine;           /* 0x20 */
    char pad_28[0x20C];
    State driven;                   /* 0x234 */
} TankState;

struct Moby {
    char pad_00[0x54];
    TankParams *params;             /* 0x54 */
    TankState *state;               /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    unsigned int fade;              /* 0x68 */
    char pad_6C[0xC];
    unsigned char scroll;           /* 0x78 */
};

extern float D_L01_002AC9D8;
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern void CameraFader_Update__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);

/* Texture scroll of the tracks for one frame at the given speed. */
static __inline__ int GetScroll(float speed, float length)
{
    return 3.0f / length * speed;
}

void Lvl01Tank_Update__FP4Mobyf(Moby *self, float dt)
{
    TankState *state = self->state;
    TankParams *params = self->params;
    StateMachine *machine = &state->machine;

    Update__12StateMachinef(machine, dt);
    self->scroll += GetScroll(params->speed, D_L01_002AC9D8);
    if (machine->current == &state->driven) {
        self->flags &= ~0x40;
        self->fade = 0xFFFFFFFF;
    } else {
        CameraFader_Update__FP4Moby(self);
    }
    GU_DamageBreakables__FPC7MATRIX4ffUi(self, 0.5f, 0.2f, 0);
}
