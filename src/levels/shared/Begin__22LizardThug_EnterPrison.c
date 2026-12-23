/* Begin__22LizardThug_EnterPrison -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the transient data of the state, then begins the common arena
 * entrance.
 */

typedef struct EnterData {
    int unk_00;                     /* 0x00 */
    unsigned char unk_04;           /* 0x04 */
    unsigned char unk_05;           /* 0x05 */
    int unk_08;                     /* 0x08 */
} EnterData;

typedef struct StateMachine {
    char pad_00[0xC];
    EnterData *data;                /* 0x0C */
} StateMachine;

typedef struct LizardThug_EnterPrison {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} LizardThug_EnterPrison;

extern void Begin__10ArenaEnter(LizardThug_EnterPrison *self);

void Begin__22LizardThug_EnterPrison(LizardThug_EnterPrison *self)
{
    EnterData *data = self->machine->data;

    data->unk_05 = 0;
    data->unk_04 = 0;
    data->unk_08 = 0;
    data->unk_00 = 0;
    Begin__10ArenaEnter(self);
}
