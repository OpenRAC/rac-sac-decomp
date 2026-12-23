/* Amoeboid_Update__FP4Mobyf -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the player unless the amoeboid is in its introduction state, then
 * advances the state machine.
 */

typedef struct State {
    char pad_00[0x50];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0x68];
} StateMachine;

typedef struct Alert_Data {
    char pad_00[0x88];
} Alert_Data;

typedef struct AmoeboidState {
    char pad_00[0x40];
    Alert_Data alert;               /* 0x40 */
    StateMachine machine;           /* 0xC8 */
    State intro;                    /* 0x138 */
} AmoeboidState;

struct Moby;

typedef struct AmoeboidParams {
    char pad_00[0x48];
    struct Moby *alertMoby;         /* 0x48 */
} AmoeboidParams;

typedef struct Moby {
    char pad_00[0x54];
    AmoeboidParams *params;         /* 0x54 */
    AmoeboidState *state;           /* 0x58 */
} Moby;

typedef struct Alert_Config Alert_Config;

extern const Alert_Config D_L16_00275C08[];

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
    Moby *alertMoby, Moby *moby, const Alert_Config *config, Alert_Data *data, const void *matrix,
    unsigned int level);
extern void Update__12StateMachinef(StateMachine *self, float dt);

static __inline__ int IsInState(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

void Amoeboid_Update__FP4Mobyf(Moby *self, float dt)
{
    AmoeboidState *state = self->state;
    AmoeboidParams *params = self->params;

    if (!IsInState(&state->machine, &state->intro)) {
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
            params->alertMoby, self, D_L16_00275C08, &state->alert, self, 2);
    }
    Update__12StateMachinef(&state->machine, dt);
}
