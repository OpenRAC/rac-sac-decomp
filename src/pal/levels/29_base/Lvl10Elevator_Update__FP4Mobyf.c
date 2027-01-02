/* Lvl10Elevator_Update__FP4Mobyf -- 972 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the elevator: waits for its door, pulls the player to the middle while
 * turning him, then moves down with him until the end height is reached.
 *
 * Both distance cases turn the player and shorten the step to a fixed length; only the
 * direction to turn to differs.
 * The w component of the offset is set and never read; the one of the new direction
 * is set and then overwritten by the rotation.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct SoundHandle SoundHandle;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    struct ElevatorParams *params; /* 0x54 */
    struct ElevatorState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x4];
    unsigned int color;         /* 0x6C */
    float timer;                /* 0x70 */
} Moby;

typedef struct ElevatorParams {
    Moby *door;                 /* 0x00 */
    float endHeight;            /* 0x04 */
} ElevatorParams;

typedef struct ElevatorState {
    char pad_00[0x1C];
    VEC4 direction;             /* 0x1C */
    unsigned int sound;         /* 0x2C */
} ElevatorState;

typedef struct State {
    char pad_00[0x12C];
} State;

typedef struct StateMachine {
    char pad_00[0xD8];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC4 forward;               /* 0x020 */
    VEC4 pos;                   /* 0x030 */
    char pad_040[0x1EC];
    Moby *ground;               /* 0x22C */
    char pad_230[0x30];
    Moby *moby;                 /* 0x260 */
    unsigned int abilities;     /* 0x264 */
    char pad_268[0x60];
    VEC3 velocity;              /* 0x2C8 */
    char pad_2D4[0x7E0];
    StateMachine states;        /* 0xAB4 */
    State stateNormal;          /* 0xB8C */
    State stateHeld;            /* 0xCB8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern char D_L29_003C4C28[];
extern const VEC3 D_L29_002BCB80;

extern float sqrtf(float x);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);
extern void PLAYER_SetDirection__FPC4VEC3P6PLAYER(const VEC3 *direction, PLAYER *player);
extern void Lvl10Elevator_Moved__FP4Moby(Moby *self);

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void SetLengthFlat(VEC4 *v, float length)
{
    float square = v->x * v->x + v->z * v->z;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    square = length / sqrtf(square);
    v->x = square * v->x;
    v->z = square * v->z;
}

static __inline__ void AddFlat(VEC4 *out, const VEC4 *v)
{
    out->x += v->x;
    out->z += v->z;
}

static __inline__ void SubtractFlat(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
    out->w = 0.0f;
}

static __inline__ float LengthSquareFlat(const VEC4 *v)
{
    return v->x * v->x + v->z * v->z;
}

void Lvl10Elevator_Update__FP4Mobyf(Moby *self, float dt)
{
    ElevatorState *state = self->state;
    ElevatorParams *params = self->params;
    PLAYER *player = g_pActivePlayer;

    switch (self->mode) {
    case 0:
        if (params->door->mode == 2) {
            self->timer += dt;
            if (self->timer >= 0.5f) {
                self->mode = 1;
                self->timer = 0.0f;
                self->color = 0xFF33DF10;
            }
        }
        break;
    case 1: {
        if (self->phase == 0) {
            if (player->ground == self && (player->abilities & 2)) {
                SetActiveState__12StateMachineP5State(&player->states, &player->stateHeld);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 1, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
            }
        } else {
            VEC4 offset;
            VEC4 direction;
            float square;

            SubtractFlat(&offset, &self->pos, &player->moby->pos);
            square = LengthSquareFlat(&offset);
            if (square < 0.4f) {
                if (square < 0.09f) {
                    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, (SoundHandle *)D_L29_003C4C28, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.125f, 0, 1, 0.0f);
                    self->phase = 0;
                    self->mode = 2;
                    break;
                }
                direction.w = 0.0f;
                VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&direction, &player->forward, &state->direction, 0.1f);
                PLAYER_SetDirection__FPC4VEC3P6PLAYER((VEC3 *)&direction, player);
                SetLengthFlat(&offset, 0.04f);
            } else {
                direction.w = 0.0f;
                VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&direction, &player->forward, &offset, 0.1f);
                PLAYER_SetDirection__FPC4VEC3P6PLAYER((VEC3 *)&direction, player);
                SetLengthFlat(&offset, 0.04f);
            }
            AddFlat(&player->pos, &offset);
        }
        break;
    }
    case 2: {
        VEC3 fall = D_L29_002BCB80;

        Add(&player->velocity, &fall);
        self->pos.y -= 1.0f / 25.0f;
        if (self->pos.y <= params->endHeight) {
            MOBY_StopSound__FUi(state->sound);
            self->pos.y = params->endHeight;
            self->mode = 3;
            SetActiveState__12StateMachineP5State(&player->states, 0);
            SetActiveState__12StateMachineP5State(&player->states, &player->stateNormal);
            self->color = 0xFF3310DF;
            self->flags |= 0x10;
        }
        Lvl10Elevator_Moved__FP4Moby(self);
        break;
    }
    }
}
