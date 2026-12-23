/* CanActivate__16GadgetBotGetHelm -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the state in level 20 when a helmet is near and the bot has none.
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

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern int G_levelId;

extern Moby *GadgetBotHelm_Find__FPC4VEC3fT0f(const VEC3 *pos, float radius, const VEC3 *dir, float angle);

/* A byte-sized truth value, like the C++ bool. */
typedef struct BoolResult {
    unsigned char value;
} BoolResult;

static __inline__ int IsFree(const Moby *moby)
{
    return moby->state->helm == 0;
}

unsigned char CanActivate__16GadgetBotGetHelm(State *self)
{
    Moby *moby;
    BoolResult canActivate;
    Moby *helm;

    if (G_levelId != 20) {
        return 0;
    }
    moby = self->machine->moby;
    helm = GadgetBotHelm_Find__FPC4VEC3fT0f(&moby->pos, 1.0f, &moby->forward, 0.0f);
    canActivate.value = 0;
    if (helm != 0) {
        canActivate.value = IsFree(self->machine->moby);
    }
    return canActivate.value;
}
