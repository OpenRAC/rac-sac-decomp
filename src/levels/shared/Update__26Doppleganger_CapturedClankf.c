/* Update__26Doppleganger_CapturedClankf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps turning the doppleganger towards the enemy target.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;


typedef struct TurnData {
    float angle; /* 0x00 */
    float speed; /* 0x04 */
} TurnData;

typedef struct StateMachine {
    char pad_00[0xC];
    TurnData *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

struct SpringParams;

extern const struct SpringParams D_L19_002BA534;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *pos);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *angle, float *speed, const VEC3 *target, const struct SpringParams *spring);

void Update__26Doppleganger_CapturedClankf(State *self, float dt)
{
    struct Moby *moby = self->machine->moby;
    TurnData *data = self->machine->data;
    VEC3 target;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
        moby, &data->angle, &data->speed, &target, &D_L19_002BA534);
}
