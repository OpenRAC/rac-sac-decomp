/* GadgetBot_ForceStopWheel__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the wheel at once when the player is in it.
 */

typedef struct WheelState {
    char pad_00[0x30];
    float speed;                    /* 0x30 */
    float unk_34;                   /* 0x34 */
} WheelState;

typedef struct GadgetBot {
    char pad_00[0x44];
    WheelState *wheel;              /* 0x44 */
} GadgetBot;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBot *state;               /* 0x58 */
} Moby;

extern Moby *D_L04_00289A14;
extern int GadgetBot_IsPlayerInWheel__Fv(void);

void GadgetBot_ForceStopWheel__Fv(void)
{
    GadgetBot *bot = D_L04_00289A14->state;

    if (GadgetBot_IsPlayerInWheel__Fv()) {
        WheelState *wheel = bot->wheel;

        wheel->speed = 0.0f;
        wheel->unk_34 = 0.0f;
    }
}
