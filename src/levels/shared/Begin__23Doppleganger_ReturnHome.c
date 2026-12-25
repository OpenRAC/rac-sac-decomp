/* Begin__23Doppleganger_ReturnHome -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the data of the state and enters its first substate.
 */

typedef struct ReturnHomeData {
    unsigned int substate;                  /* 0x00 */
    int field_04;                           /* 0x04 */
} ReturnHomeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ReturnHomeData *data;                   /* 0x0C */
} StateMachine;

typedef struct State {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} State;

extern void ChangeSubstate__23Doppleganger_ReturnHomeUi(State *self, unsigned int substate);

void Begin__23Doppleganger_ReturnHome(State *self)
{
    ReturnHomeData *data = self->machine->data;

    data->substate = 0;
    data->field_04 = 0;
    ChangeSubstate__23Doppleganger_ReturnHomeUi(self, 0);
}
