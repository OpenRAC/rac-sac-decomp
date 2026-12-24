/* Begin__17TakeDownClankFail -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the failed take-down on Clank: plays the animation and places the moby
 * 0.7 units from the player, on the line between the two.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct KlunkState {
    char pad_00[0x7C];
    int anim;                       /* 0x7C */
} KlunkState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    KlunkState *state;              /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop,
                                               int restart, float start);
extern void Klunk_SyncToGround__FP4Moby(Moby *moby);

static __inline__ void SetLength(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;

    if (!(scale < 9.53674316e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->y = scale * v->y;
    }
}

void Begin__17TakeDownClankFail(State *self)
{
    Moby *moby;
    const VEC3 *target;
    VEC2 offset;

    CONTROLLER_SetActiveContext__FUi(0x20);
    moby = self->machine->moby;
    moby->state->anim = 8;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
    target = &g_pActivePlayer->pos;
    offset.x = target->x - moby->pos.x;
    offset.y = target->z - moby->pos.z;
    SetLength(&offset, -0.7f);
    moby->pos.x = target->x + offset.x;
    moby->pos.z = target->z + offset.y;
    Klunk_SyncToGround__FP4Moby(moby);
}
