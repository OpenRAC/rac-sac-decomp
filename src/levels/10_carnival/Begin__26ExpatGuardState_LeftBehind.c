/* Begin__26ExpatGuardState_LeftBehind -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the state in which the guard stays behind: clears its data and enters the
 * first substate.
 */

typedef struct LeftBehindData {
    unsigned char unk_00;           /* 0x00 */
    char pad_01[3];
    int unk_04;                     /* 0x04 */
} LeftBehindData;

typedef struct StateMachine {
    char pad_00[0xC];
    LeftBehindData *data;           /* 0x0C */
} StateMachine;

typedef struct ExpatGuardState_LeftBehind {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_LeftBehind;

extern void ChangeSubstate__26ExpatGuardState_LeftBehindUi(ExpatGuardState_LeftBehind *self, unsigned int substate);

void Begin__26ExpatGuardState_LeftBehind(ExpatGuardState_LeftBehind *self)
{
    LeftBehindData *data = self->machine->data;

    data->unk_00 = 0;
    data->unk_04 = 0;
    ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 0);
}
