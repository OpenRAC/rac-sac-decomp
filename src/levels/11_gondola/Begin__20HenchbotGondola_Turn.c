/* Begin__20HenchbotGondola_Turn -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the turning animation and copies the x and z of the zero vector into
 * two fields of the object.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct TurnData {
    char pad_00[0x64];
    float unk_64; /* 0x64 */
    float unk_68; /* 0x68 */
} TurnData;

typedef struct Moby {
    char pad_00[0x58];
    TurnData *state; /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern VEC3 g_zeroVec3;

void Begin__20HenchbotGondola_Turn(State *self)
{
    Moby *moby = self->machine->moby;
    TurnData *data = moby->state;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
    data->unk_64 = g_zeroVec3.x;
    data->unk_68 = g_zeroVec3.z;
}
