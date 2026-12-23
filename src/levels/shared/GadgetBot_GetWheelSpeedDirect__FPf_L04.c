/* GadgetBot_GetWheelSpeedDirect__FPf -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the speed of the wheel the gadget bot runs in. Returns 0 when the bot is
 * not in its wheel state.
 */

typedef struct WheelState {
    char pad_00[0x30];
    float speed;                    /* 0x30 */
} WheelState;

typedef struct WheelOwner {
    char pad_00[0xC];
    WheelState *wheel;              /* 0x0C */
} WheelOwner;

typedef struct BotState {
    char pad_00[4];
    WheelOwner *owner;              /* 0x04 */
} BotState;

typedef struct GadgetBot {
    char pad_00[0x3C];
    BotState *current;              /* 0x3C */
    char pad_40[0x158];
    BotState inWheel;               /* 0x198 */
} GadgetBot;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBot *state;               /* 0x58 */
} Moby;

extern Moby *D_L04_00289A14;

int GadgetBot_GetWheelSpeedDirect__FPf(float *speed)
{
    GadgetBot *bot = D_L04_00289A14->state;

    if (bot->current == &bot->inWheel) {
        *speed = bot->current->owner->wheel->speed;
        return 1;
    }
    return 0;
}
