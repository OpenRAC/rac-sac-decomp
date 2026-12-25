/* Update__12ChuuninClonef -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the clone animation is over, moves the enemy to a new position,
 * creates its two copies and goes on to the next state.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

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

/* The state that spawns copies of the enemy. */
typedef struct ChuuninClone {
    State base; /* 0x00 */
    struct ChuuninClone *parent; /* 0x0C */
    struct Moby *children[2]; /* 0x10 */
    unsigned char spawnsLeft; /* 0x18 */
    signed char numChildren; /* 0x19 */
} ChuuninClone;

typedef struct ChuuninContent {
    char pad_00[0x20];
    StateMachine machine; /* 0x20 */
    char pad_34[0x8C];
    State afterClone; /* 0xC0 */
} ChuuninContent;

struct Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos; /* 0x30 */
    char pad_40[0x14];
    struct Navigate *params; /* 0x54 */
    ChuuninContent *state; /* 0x58 */
} Moby;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Chuunin_GetSpawnPosition__FP4VEC4T0P8Navigateb(VEC4 *center, VEC4 *out, struct Navigate *navigate, int nearby);
extern Moby *Chuunin_Create__FP4Moby(Moby *self);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Update__12ChuuninClonef(ChuuninClone *self, float deltaTime)
{
    Moby *moby = self->base.machine->moby;
    struct Navigate *navigate = moby->params;
    ChuuninContent *state = moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        VEC4 center;
        unsigned int i;

        self->spawnsLeft--;
        Copy(&center, &moby->pos);
        Chuunin_GetSpawnPosition__FP4VEC4T0P8Navigateb(&center, &moby->pos, navigate, 0);
        self->numChildren = 0;
        for (i = 0; i < 2; i++) {
            Moby *child = Chuunin_Create__FP4Moby(moby);

            if (child != 0) {
                self->numChildren++;
                self->children[i] = child;
            }
        }
        SetActiveState__12StateMachineP5State(&state->machine, &state->afterClone);
    }
}
