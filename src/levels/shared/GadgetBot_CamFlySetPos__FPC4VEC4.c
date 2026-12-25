/* GadgetBot_CamFlySetPos__FPC4VEC4 -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the bot that the player controls to a position given by the fly camera,
 * makes the state at offset 0x13C its active one and places the other bots around
 * it.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    char pad_00[0x4];
} StateMachine;

typedef struct GadgetBotState {
    char pad_00[0x38];
    StateMachine machine; /* 0x038 */
    char pad_3C[0x100];
    State state_13C; /* 0x13C */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos; /* 0x30 */
    char pad_40[0x18];
    GadgetBotState *state; /* 0x58 */
} Moby;

typedef struct PlayerBot {
    Moby *moby;
} PlayerBot;

extern PlayerBot D_L04_00289A14;
extern unsigned char D_L04_00289A1D;
extern void GBNavArea_RemoveBot__FP4Moby(Moby *moby);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GadgetBot_PlaceBotsAroundPlayer__Fb(int force);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GadgetBot_CamFlySetPos__FPC4VEC4(const VEC4 *pos)
{
    GadgetBotState *state;

    if (D_L04_00289A14.moby != 0) {
        if (D_L04_00289A1D) {
            GBNavArea_RemoveBot__FP4Moby(D_L04_00289A14.moby);
        }
        state = D_L04_00289A14.moby->state;
        Copy3(&D_L04_00289A14.moby->pos, pos);
        MOBY_Moved__FP4Moby(D_L04_00289A14.moby);
        SetActiveState__12StateMachineP5State(&state->machine, &state->state_13C);
        GadgetBot_PlaceBotsAroundPlayer__Fb(0);
    }
}
