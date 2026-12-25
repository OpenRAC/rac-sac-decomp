/* GetDesiredState__20BasicNavigateToPoint -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves for the arrival state when the point was reached and for the blocked
 * state, if there is one, when it cannot be; otherwise stays in this state.
 */

typedef struct BasicNavigateToPointData {
    int result;              /* 0x00 */
} BasicNavigateToPointData;

typedef struct StateMachine {
    char pad_00[0xC];
    BasicNavigateToPointData *data;  /* 0x0C */
} StateMachine;

typedef struct BasicNavigateToPoint {
    int unk_00;
    StateMachine *machine;                 /* 0x04 */
    char pad_08[0xC];
    struct BasicNavigateToPoint *arrived;  /* 0x14 */
    struct BasicNavigateToPoint *blocked;  /* 0x18 */
} BasicNavigateToPoint;

BasicNavigateToPoint *GetDesiredState__20BasicNavigateToPoint(BasicNavigateToPoint *self)
{
    int result = self->machine->data->result;

    if (result == 0)
        return self->arrived;
    if (self->blocked != 0 && result == 2)
        return self->blocked;
    return self;
}
