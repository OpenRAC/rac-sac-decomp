/* Update__12ChuuninEnterf -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Eases the enemy along its entry while the animation plays and goes on to
 * cloning once it is over.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct State {
    int unk_00; /* 0x00 */
    struct StateMachine *machine; /* 0x04 */
    const void *vtbl; /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x4];
    State *current; /* 0x04 */
    char pad_08[0x4];
    void *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

/* Start and end of the entry on the ground plane. */
typedef struct ChuuninEnterData {
    VEC2 start; /* 0x00 */
    VEC2 end; /* 0x08 */
} ChuuninEnterData;

typedef struct ChuuninContent {
    char pad_00[0xA4];
    State clone; /* 0xA4 */
} ChuuninContent;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    ChuuninContent *state; /* 0x58 */
} Moby;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

/* Smooth step between two values. */
static __inline__ float Ease(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    t2 = t * t;
    return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
}

void Update__12ChuuninEnterf(State *self, float deltaTime)
{
    Moby *moby = self->machine->moby;
    ChuuninEnterData *data = self->machine->data;
    ChuuninContent *state = moby->state;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (time <= 0.733333349f) {
        float t;

        t = time / 0.733333349f;
        moby->matrix.pos.x = Ease(&data->start.x, &data->end.x, t);
        moby->matrix.pos.z = Ease(&data->start.y, &data->end.y, t);
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        SetActiveState__12StateMachineP5State(self->machine, &state->clone);
    }
}
