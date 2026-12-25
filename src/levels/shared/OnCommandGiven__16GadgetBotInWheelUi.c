/* OnCommandGiven__16GadgetBotInWheelUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Any command but 1 makes the bot leave the wheel.
 */

typedef struct State State;

typedef struct StateMachine {
    char pad_00[4];
    State *active;                  /* 0x04 */
    char pad_08[4];
    struct WheelData *data;         /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

typedef struct WheelData {
    char pad_00[0x10];
    unsigned char leave;            /* 0x10 */
} WheelData;

void OnCommandGiven__16GadgetBotInWheelUi(State *self, unsigned int command)
{
    WheelData *data = self->machine->data;

    if (command != 1)
        data->leave = 1;
}
