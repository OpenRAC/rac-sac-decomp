/* Doppleganger_PostAnimCallback__FP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the alert detection of the doppleganger unless one of five of its states is
 * current, cries for help when it has just noticed the player, then runs the animation callbacks
 * of the state machine and of the effects.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;


typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    State *first; /* 0x00 */
    State *current; /* 0x04 */
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct Alert_Data {
    char pad_00[0x10];
    int level; /* 0x10 */
} Alert_Data;

typedef struct AudioEventParams {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int type; /* 0x10 */
    unsigned char unk_14;
} AudioEventParams;

typedef struct DopplegangerParams {
    char pad_00[0x38];
    struct Moby *alertMoby; /* 0x38 */
    char pad_3C[0x26];
    unsigned char field_62; /* 0x62 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x40];
    EffectCallbackManager effects; /* 0x40 */
    Alert_Data alert; /* 0x44 */
    char pad_58[0x84];
    StateMachine machine; /* 0xDC */
    char pad_E4[0x2C];
    State state_110;
    char pad_114[0xC];
    State state_120;
    char pad_124[0x11C];
    State state_240;
    char pad_244[0x60];
    State state_2A4;
    char pad_2A8[0x20];
    State state_2C8;
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x18];
    DopplegangerParams *params; /* 0x54 */
    DopplegangerState *state; /* 0x58 */
} Moby;

extern const int D_L19_002BA7D8[];
extern const AudioEventParams G_defaultEnemyCryForHelp;

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(void *moby, void *owner, const void *config, void *data, const void *matrix, unsigned int level);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int type, int flag);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *machine, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *manager, Moby *moby);

void Doppleganger_PostAnimCallback__FP4Moby(Moby *self)
{
    DopplegangerState *state = self->state;
    DopplegangerParams *params = self->params;
    State *current = state->machine.current;

    if (current != &state->state_110 && current != &state->state_120 && current != &state->state_2A4
        && current != &state->state_2C8 && current != &state->state_240) {
        int oldLevel = state->alert.level;
        unsigned int range = params->field_62 ? 2 : 1;
        int noticed = Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
            params->alertMoby, self, D_L19_002BA7D8, &state->alert, self, range);

        if (!params->field_62 && oldLevel == 0 && noticed) {
            const AudioEventParams *cry = &G_defaultEnemyCryForHelp;

            AudioEvent_Create__FffffPC4VEC3Uib(
                cry->unk_00, cry->unk_04, cry->unk_08, cry->unk_0C, &self->pos, cry->type, cry->unk_14);
        }
    }
    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
