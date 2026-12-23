/* STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the state that belongs to the current alert level, or the given state when
 * the level is unknown.
 */

typedef struct State State;

typedef struct AlertStatus {
    char pad_00[0x10];
    int level;                              /* 0x10 */
} AlertStatus;

typedef struct AlertBehaviorData {
    AlertStatus *status;                    /* 0x00 */
    char pad_04[8];
    State *state0;                          /* 0x0C */
    State *state1;                          /* 0x10 */
    State *state2;                          /* 0x14 */
    State *state3;                          /* 0x18 */
} AlertBehaviorData;

State *STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(State *state, AlertBehaviorData *data)
{
    switch (data->status->level) {
    case 0:
        return data->state0;
    case 2:
        return data->state2;
    case 1:
        return data->state1;
    case 3:
        return data->state3;
    default:
        return state;
    }
}
