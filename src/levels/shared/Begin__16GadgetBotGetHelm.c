/* Begin__16GadgetBotGetHelm -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the helmet to fetch, starts the pick-up animation and clears the
 * turning speed and angle.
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

typedef struct HelmState {
    char pad_000[0x220];
    struct Moby *helm; /* 0x220 */
} HelmState;

typedef struct Anim {
    char pad_00[0x10];
    float speed; /* 0x10 */
} Anim;

typedef struct Moby {
    VEC4 right;        /* 0x00 */
    VEC4 up;           /* 0x10 */
    VEC3 forward;      /* 0x20 */
    float unk_2C;
    VEC3 pos;          /* 0x30 */
    char pad_3C[0xC];
    struct Anim *anim; /* 0x48 */
    char pad_4C[0xC];
    HelmState *state;  /* 0x58 */
} Moby;

typedef struct TurnData {
    float speed; /* 0x00 */
    float angle; /* 0x04 */
} TurnData;

typedef struct StateMachine {
    char pad_00[0xC];
    TurnData *data; /* 0x0C */
    Moby *moby;     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern VEC3 g_zeroVec3;

extern Moby *GadgetBotHelm_Find__FPC4VEC3fT0f(const VEC3 *pos, float radius, const VEC3 *dir, float angle);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void Begin__16GadgetBotGetHelm(State *self)
{
    Moby *moby = self->machine->moby;
    TurnData *data = self->machine->data;
    HelmState *state = moby->state;

    state->helm = GadgetBotHelm_Find__FPC4VEC3fT0f(&moby->pos, 1.0f, &moby->forward, 0.0f);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 25, 0.125f, 0, 1, 0.0f);
    moby->anim->speed = 1.0f;
    data->speed = g_zeroVec3.x;
    data->angle = g_zeroVec3.z;
}
